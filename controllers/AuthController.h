#pragma once
#include <drogon/drogon.h>
using namespace drogon;

class AuthController {
public:
    static void login(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
};