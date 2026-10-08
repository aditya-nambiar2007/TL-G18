#include "http_post.h"

http_post::http_post(const String &baseUrl, const String &id, const String &pwd, int timeoutMs) {
    _baseUrl = baseUrl;
    _id = id;
    _pwd = pwd;
    _timeout = timeoutMs;
}

void http_post::setBaseUrl(const String &baseUrl) {
    _baseUrl = baseUrl;
}

String http_post::formatUrl(const String &path) {
    if (path.startsWith("http://") || path.startsWith("https://")) {
        return path; // Already a complete URL
    }
    String fullUrl = _baseUrl;
    if (!fullUrl.endsWith("/") && !path.startsWith("/")) {
        fullUrl += "/";
    }
    fullUrl += path;
    return fullUrl;
}

bool http_post::login(const String &loginPath) {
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
        // Extract token from JSON response payload {"ok":true,"token":"..."}
        int tokenIdx = res.payload.indexOf("\"token\":\"");
        if (tokenIdx != -1) {
            int start = tokenIdx + 9;
            int end = res.payload.indexOf("\"", start);
            if (end != -1) {
                _authToken = res.payload.substring(start, end);
                return true;
            }
        }
        // Fallback if payload is raw token string
        _authToken = res.payload;
        _authToken.trim();
        return true;
    }

    return false;
}

HTTPResponse http_post::post(const String &path, const String &payload, const String &contentType, bool retryOnAuthError) {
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

    // Re-authenticate and retry once on HTTP 401 Unauthorized or failure
    if ((!response.success || httpCode == 401) && retryOnAuthError) {
        if (login()) {
            return post(path, payload, contentType, false); // Retry with retryOnAuthError set to false
        }
    }

    return response;
}

HTTPResponse http_post::postJSON(const String &path, const String &jsonPayload, bool retryOnAuthError) {
    return post(path, jsonPayload, "application/json", retryOnAuthError);
}

HTTPResponse http_post::postHTTPS(const String &path, const String &jsonPayload, bool allowInsecure, const char *rootCA, bool retryOnAuthError) {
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

    // Re-authenticate and retry once on HTTP 401 Unauthorized or failure
    if ((!response.success || httpCode == 401) && retryOnAuthError) {
        if (login()) {
            return postHTTPS(path, jsonPayload, allowInsecure, rootCA, false);
        }
    }

    return response;
}
