#include "AdminController.h"
#include <drogon/orm/DbClient.h>
#include <drogon/utils/Utilities.h>

using namespace drogon::orm;

void AdminController::listarUsuarios(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto client = app().getDbClient("default");
    client->execSqlAsync("SELECT * FROM usuarios ORDER BY id ASC",
        [callback](const Result &r) {
            Json::Value lista(Json::arrayValue);
            for (auto row : r) {
                Json::Value u;
                u["id"] = row["id"].as<int>();
                u["nombres"] = row["nombres"].as<std::string>();
                u["email"] = row["email"].as<std::string>();
                u["rol"] = row["rol"].as<std::string>();
                lista.append(u);
            }
            auto resp = HttpResponse::newHttpJsonResponse(lista);
            callback(resp);
        },
        [callback](const DrogonDbException &e) { callback(HttpResponse::newHttpResponse()); }
    );
}

void AdminController::crearUsuario(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto json = req->getJsonObject();
    auto client = app().getDbClient("default");
    
    std::string n = (*json)["nombres"].asString();
    std::string a = (*json)["apellidos"].asString();
    std::string e = (*json)["email"].asString();
    std::string p = drogon::utils::getSha256((*json)["password"].asString()); // Encriptar
    std::string r = (*json)["rol"].asString();

    client->execSqlAsync("INSERT INTO usuarios (nombres, apellidos, email, password, rol) VALUES ($1, $2, $3, $4, $5)",
        [callback](const Result &r) {
            Json::Value ok; ok["estado"] = "ok";
            callback(HttpResponse::newHttpJsonResponse(ok));
        },
        [callback](const DrogonDbException &e) {
            Json::Value err; err["estado"] = "error"; err["mensaje"] = e.base().what();
            callback(HttpResponse::newHttpJsonResponse(err));
        },
        n, a, e, p, r
    );
}

void AdminController::borrarUsuario(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto json = req->getJsonObject();
    int id = (*json)["id"].asInt();
    auto client = app().getDbClient("default");
    
    client->execSqlAsync("DELETE FROM usuarios WHERE id=$1",
        [callback](const Result &r) {
            Json::Value ok; ok["estado"] = "ok";
            callback(HttpResponse::newHttpJsonResponse(ok));
        },
        [callback](const DrogonDbException &e) { callback(HttpResponse::newHttpResponse()); },
        id
    );
}