#ifndef HTTP_POST_H
#define HTTP_POST_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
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
    String _id;
    String _pwd;
    String _authToken;
    WiFiClientSecure _secureClient;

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

public:
    inline http_post(const String &baseUrl, const String &id = ESP_ID, const String &pwd = ESP_PWD, int timeoutMs = 5000) {
        _baseUrl = baseUrl;
        _id = id;
        _pwd = pwd;
        _timeout = timeoutMs;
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

    inline HTTPResponse post(const String &path, const String &payload, const String &contentType = "application/json", bool retryOnAuthError = true) {
        HTTPResponse response = {-1, "", false};
        HTTPClient http;

        String fullUrl = formatUrl(path);

        http.setTimeout(_timeout);
        if (!http.begin(fullUrl)) {
            response.payload = "Failed to connect/parse URL";
            return response;
        }

        http.addHeader("Content-Type", contentType);
        if (_authToken.length() > 0) {
            http.addHeader("Authorization", "Bearer " + _authToken);
        }

        int httpCode = http.POST(payload);
        response.statusCode = httpCode;

        if (httpCode > 0) {
            response.payload = http.getString();
            if (httpCode >= 200 && httpCode < 300) {
                response.success = true;
            }
        } else {
            response.payload = http.errorToString(httpCode);
        }

        http.end();

        if ((!response.success || httpCode == 401) && retryOnAuthError) {
            if (login()) {
                return post(path, payload, contentType, false);
            }
        }

        return response;
    }

    inline HTTPResponse postJSON(const String &path, const String &jsonPayload, bool retryOnAuthError = true) {
        return post(path, jsonPayload, "application/json", retryOnAuthError);
    }

    inline HTTPResponse postHTTPS(const String &path, const String &jsonPayload, bool allowInsecure = true, const char *rootCA = nullptr, bool retryOnAuthError = true) {
        HTTPResponse response = {-1, "", false};
        HTTPClient http;

        String fullUrl = formatUrl(path);

        if (rootCA != nullptr) {
            _secureClient.setCACert(rootCA);
        } else if (allowInsecure) {
            _secureClient.setInsecure();
        }

        http.setTimeout(_timeout);
        if (!http.begin(_secureClient, fullUrl)) {
            response.payload = "Failed to initiate HTTPS connection";
            return response;
        }

        http.addHeader("Content-Type", "application/json");
        if (_authToken.length() > 0) {
            http.addHeader("Authorization", "Bearer " + _authToken);
        }

        int httpCode = http.POST(jsonPayload);
        response.statusCode = httpCode;

        if (httpCode > 0) {
            response.payload = http.getString();
            if (httpCode >= 200 && httpCode < 300) {
                response.success = true;
            }
        } else {
            response.payload = http.errorToString(httpCode);
        }

        http.end();

        if ((!response.success || httpCode == 401) && retryOnAuthError) {
            if (login()) {
                return postHTTPS(path, jsonPayload, allowInsecure, rootCA, false);
            }
        }

        return response;
    }
};

#endif
