#include "AuthController.h"
#include <drogon/orm/DbClient.h>
#include <drogon/utils/Utilities.h>

using namespace drogon::orm;

void AuthController::login(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto json = req->getJsonObject();
    Json::Value respuesta;

    if (!json) {
        callback(HttpResponse::newHttpResponse());
        return;
    }

    std::string email = (*json)["email"].asString();
    std::string passRaw = (*json)["password"].asString();
    std::string passHash = drogon::utils::getSha256(passRaw);
    LOG_INFO << "HASH GENERADO: " << passHash; // <--- ESTO ES CRUCIAL

    auto client = app().getDbClient("default");

    client->execSqlAsync("SELECT id, nombres, rol FROM usuarios WHERE email=$1 AND password=$2",
        [callback, respuesta](const Result &r) mutable {
            if (r.size() > 0) {
                respuesta["estado"] = "ok";
                respuesta["mensaje"] = "Bienvenido";
                respuesta["usuario"] = r[0]["nombres"].as<std::string>();
                respuesta["rol"] = r[0]["rol"].as<std::string>();
                respuesta["id"] = r[0]["id"].as<int>();
            } else {
                respuesta["estado"] = "error";
                respuesta["mensaje"] = "Credenciales incorrectas";
            }
            auto resp = HttpResponse::newHttpJsonResponse(respuesta);
            callback(resp);
        },
        [callback](const DrogonDbException &e) {
            auto resp = HttpResponse::newHttpResponse();
            resp->setBody("Error DB");
            callback(resp);
        },
        email, passHash
    );
}