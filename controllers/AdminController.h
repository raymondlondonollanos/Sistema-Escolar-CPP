#pragma once
#include <drogon/drogon.h>
using namespace drogon;

class AdminController {
public:
    static void listarUsuarios(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
    static void crearUsuario(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
    static void borrarUsuario(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
};