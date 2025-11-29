#include "ExamController.h"
#include <drogon/orm/DbClient.h>

using namespace drogon::orm;

// 1. LISTAR PRUEBAS DISPONIBLES
void ExamController::getPruebas(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto client = app().getDbClient("default");
    client->execSqlAsync("SELECT * FROM pruebas",
        [callback](const Result &r) {
            Json::Value lista(Json::arrayValue);
            for (auto row : r) {
                Json::Value examen;
                examen["id"] = row["id"].as<int>();
                examen["nombre"] = row["nombre"].as<std::string>();
                examen["materia"] = row["materia"].as<std::string>();
                examen["descripcion"] = row["descripcion"].as<std::string>();
                lista.append(examen);
            }
            auto resp = HttpResponse::newHttpJsonResponse(lista);
            callback(resp);
        },
        [callback](const DrogonDbException &e) {
            auto resp = HttpResponse::newHttpResponse();
            resp->setStatusCode(k500InternalServerError);
            callback(resp);
        }
    );
}

// 2. OBTENER PREGUNTAS DE UN EXAMEN
void ExamController::getPreguntas(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto id = req->getParameter("prueba_id");
    if(id.empty()) {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k400BadRequest);
        callback(resp);
        return;
    }

    auto client = app().getDbClient("default");
    // OJO: No enviamos la respuesta correcta al frontend para evitar trampas
    client->execSqlAsync("SELECT id, enunciado, opcion_a, opcion_b, opcion_c, opcion_d FROM preguntas WHERE prueba_id = $1",
        [callback](const Result &r) {
            Json::Value lista(Json::arrayValue);
            for (auto row : r) {
                Json::Value p;
                p["id"] = row["id"].as<int>();
                p["enunciado"] = row["enunciado"].as<std::string>();
                p["a"] = row["opcion_a"].as<std::string>();
                p["b"] = row["opcion_b"].as<std::string>();
                p["c"] = row["opcion_c"].as<std::string>();
                p["d"] = row["opcion_d"].as<std::string>();
                lista.append(p);
            }
            auto resp = HttpResponse::newHttpJsonResponse(lista);
            callback(resp);
        },
        [callback](const DrogonDbException &e) {
            auto resp = HttpResponse::newHttpResponse();
            callback(resp);
        },
        id
    );
}

// 3. CALIFICAR EXAMEN
void ExamController::calificar(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto json = req->getJsonObject();
    if (!json) { callback(HttpResponse::newHttpResponse()); return; }

    int usuario_id = (*json)["usuario_id"].asInt();
    int prueba_id = (*json)["prueba_id"].asInt();
    Json::Value respuestasUsuario = (*json)["respuestas"];

    auto client = app().getDbClient("default");

    // Traemos las respuestas correctas de la DB para comparar
    client->execSqlAsync("SELECT id, respuesta_correcta FROM preguntas WHERE prueba_id = $1",
        [callback, usuario_id, prueba_id, respuestasUsuario, client](const Result &r) {
            int total = r.size();
            int aciertos = 0;
            if (total == 0) { callback(HttpResponse::newHttpResponse()); return; }

            for (auto row : r) {
                std::string idStr = std::to_string(row["id"].as<int>());
                // Si el usuario respondió esta pregunta...
                if (respuestasUsuario.isMember(idStr)) {
                    // Y la respuesta coincide con la de la DB...
                    if (respuestasUsuario[idStr].asString() == row["respuesta_correcta"].as<std::string>()) {
                        aciertos++;
                    }
                }
            }
            double nota = (5.0 * aciertos) / total;

            // Guardamos la nota
            client->execSqlAsync(
                "INSERT INTO resultados (usuario_id, prueba_id, nota) VALUES ($1, $2, $3)",
                [callback, nota, aciertos, total](const Result &r) {
                    Json::Value exito;
                    exito["estado"] = "ok";
                    exito["nota"] = nota;
                    exito["mensaje"] = "Aciertos: " + std::to_string(aciertos) + "/" + std::to_string(total);
                    callback(HttpResponse::newHttpJsonResponse(exito));
                },
                [callback](const DrogonDbException &e) {
                    Json::Value err; err["estado"] = "error"; err["mensaje"] = "Ya presentaste este examen.";
                    callback(HttpResponse::newHttpJsonResponse(err));
                },
                usuario_id, prueba_id, nota
            );
        },
        [callback](const DrogonDbException &e) { callback(HttpResponse::newHttpResponse()); },
        prueba_id
    );
}