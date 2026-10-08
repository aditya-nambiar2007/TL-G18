#ifndef HTTP_POST_H
#define HTTP_POST_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "../arduino_secrets.h"

const String id = "";
const String pwd = "";

struct HTTPResponse {
    int statusCode;
    String payload;
    bool success;
};

class http_post {
private:
    int _timeout;
    String _baseUrl;
    String _id = id;
    String _pwd = pwd;
    String _authToken;
    WiFiClientSecure _secureClient;

    // Helper to join base URL and endpoint path safely
    String formatUrl(const String &path);

public:
    http_post(const String &baseUrl, int timeoutMs = 5000);

    void setBaseUrl(const String &baseUrl);

    // Authentication function
    bool login(const String &loginPath = "/api/login");

    // Standard HTTP POST
    HTTPResponse post(const String &path, const String &payload, const String &contentType = "text/plain", bool retryOnAuthError = true);

    // JSON Helper
    HTTPResponse postJSON(const String &path, const String &jsonPayload, bool retryOnAuthError = true);

    // HTTPS POST
    HTTPResponse postHTTPS(const String &path, const String &jsonPayload, bool allowInsecure = true, const char *rootCA = nullptr, bool retryOnAuthError = true);
};

#endif