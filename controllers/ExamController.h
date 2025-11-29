#pragma once
#include <drogon/drogon.h>

using namespace drogon;

class ExamController {
public:
    static void getPruebas(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
    static void getPreguntas(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
    static void calificar(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
};