#ifndef HTTP_POST_H
#define HTTP_POST_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WiFi.h>
#include "../arduino_secrets.h"

struct HTTPResponse {
    int statusCode;
    String payload;
    bool success;
};

class http_post {
private:
    int _timeout;
    String _baseUrl;
    String _id = ESP_ID;
    String _pwd = ESP_PWD;
    String _authToken;

    // --- FIX: heap-allocated clients so they are NEVER created on the stack
    //     inside loop(). Stack-allocating HTTPClient (~500 B) on every call
    //     from loop() was exhausting the ESP32 stack and causing panics.
    HTTPClient       *_http;          // reused for plain HTTP
    WiFiClientSecure *_secureClient;  // reused for HTTPS

    inline String formatUrl(const String &path) {
        if (path.startsWith("http://") || path.startsWith("https://")) {
            return path;
        }
        String fullUrl = _baseUrl;
        if (!fullUrl.endsWith("/") && !path.startsWith("/")) {
            fullUrl += "/";
        }
        fullUrl += path;
        return fullUrl;
    }

    // Guard: returns false (with a log) when WiFi is not connected.
    inline bool wifiReady() {
        if (WiFi.status() != WL_CONNECTED) {
            Serial.println("[http_post] WiFi not connected – skipping request.");
            return false;
        }
        return true;
    }

public:
    inline http_post(const String &baseUrl, int timeoutMs = 5000) {
        _baseUrl = baseUrl;
        _timeout = timeoutMs;
        // Allocate on the heap once; reused for every request.
        _http         = new HTTPClient();
        _secureClient = new WiFiClientSecure();
    }

    // Prevent copies – these objects own heap resources.
    http_post(const http_post &) = delete;
    http_post &operator=(const http_post &) = delete;

    ~http_post() {
        delete _http;
        delete _secureClient;
    }

    inline void setBaseUrl(const String &baseUrl) {
        _baseUrl = baseUrl;
    }

    inline bool login(const String &loginPath = "/api/esp32/login") {
        if (_id.length() == 0 || _pwd.length() == 0) {
            return false;
        }

        String fullUrl = formatUrl(loginPath);
        String body = "{\"id\":\"" + _id + "\",\"password\":\"" + _pwd + "\"}";

        HTTPResponse res;
        if (fullUrl.startsWith("https://")) {
            res = postHTTPS(loginPath, body, true, nullptr, false);
        } else {
            res = postJSON(loginPath, body, false);
        }

        if (res.success) {
            int tokenIdx = res.payload.indexOf("\"token\":\"");
            if (tokenIdx != -1) {
                int start = tokenIdx + 9;
                int end = res.payload.indexOf("\"", start);
                if (end != -1) {
                    _authToken = res.payload.substring(start, end);
                    return true;
                }
            }
            _authToken = res.payload;
            _authToken.trim();
            return true;
        }

        return false;
    }

    inline HTTPResponse post(const String &path, const String &payload,
                             const String &contentType = "application/json",
                             bool retryOnAuthError = true) {
        HTTPResponse response = {-1, "", false};

        if (!wifiReady()) {
            response.payload = "WiFi not connected";
            return response;
        }

        String fullUrl = formatUrl(path);

        // Reuse the heap-allocated HTTPClient – no stack bloat.
        _http->setTimeout(_timeout);
        if (!_http->begin(fullUrl)) {
            response.payload = "Failed to connect/parse URL";
            return response;
        }

        _http->addHeader("Content-Type", contentType);
        if (_authToken.length() > 0) {
            _http->addHeader("Authorization", "Bearer " + _authToken);
        }

        int httpCode = _http->POST(payload);
        response.statusCode = httpCode;

        if (httpCode > 0) {
            response.payload = _http->getString();
            if (httpCode >= 200 && httpCode < 300) {
                response.success = true;
            }
        } else {
            response.payload = _http->errorToString(httpCode);
        }

        _http->end();

        if ((!response.success || httpCode == 401) && retryOnAuthError) {
            if (login()) {
                return post(path, payload, contentType, false);
            }
        }

        return response;
    }

    inline HTTPResponse postJSON(const String &path, const String &jsonPayload,
                                 bool retryOnAuthError = true) {
        return post(path, jsonPayload, "application/json", retryOnAuthError);
    }

    inline HTTPResponse postHTTPS(const String &path, const String &jsonPayload,
                                  bool allowInsecure = true,
                                  const char *rootCA = nullptr,
                                  bool retryOnAuthError = true) {
        HTTPResponse response = {-1, "", false};

        if (!wifiReady()) {
            response.payload = "WiFi not connected";
            return response;
        }

        String fullUrl = formatUrl(path);

        if (rootCA != nullptr) {
            _secureClient->setCACert(rootCA);
        } else if (allowInsecure) {
            _secureClient->setInsecure();
        }

        // Reuse the heap-allocated HTTPClient – no stack bloat.
        _http->setTimeout(_timeout);
        if (!_http->begin(*_secureClient, fullUrl)) {
            response.payload = "Failed to initiate HTTPS connection";
            return response;
        }

        _http->addHeader("Content-Type", "application/json");
        if (_authToken.length() > 0) {
            _http->addHeader("Authorization", "Bearer " + _authToken);
        }

        int httpCode = _http->POST(jsonPayload);
        response.statusCode = httpCode;

        if (httpCode > 0) {
            response.payload = _http->getString();
            if (httpCode >= 200 && httpCode < 300) {
                response.success = true;
            }
        } else {
            response.payload = _http->errorToString(httpCode);
        }

        _http->end();

        if ((!response.success || httpCode == 401) && retryOnAuthError) {
            if (login()) {
                return postHTTPS(path, jsonPayload, allowInsecure, rootCA, false);
            }
        }

        return response;
    }
};

#endif
