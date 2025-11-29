#include <drogon/drogon.h>
#include <drogon/orm/DbClient.h>
#include "controllers/AuthController.h"
#include "controllers/AdminController.h"
#include "controllers/ExamController.h"

using namespace drogon;
using namespace drogon::orm;

int main() {
    app().setThreadNum(4);
    app().addListener("0.0.0.0", 8080);

    // BASE DE DATOS
    app().createDbClient("postgresql", "127.0.0.1", 5432, "sistema_escolar", "postgres", "Emi12909", 1, "default");

    // FRONTEND (Ruta absoluta a tu carpeta www)
    app().setDocumentRoot(R"(C:\Users\Usuario\source\repos\SistemaEscolar\www)");
    app().setHomePage("index.html");

    // TRUCO ANTI-LINKER
    LOG_INFO << "Auth: " << typeid(AuthController).name();
    LOG_INFO << "Admin: " << typeid(AdminController).name();

    // RUTAS BLINDADAS (Lambdas)
    app().registerHandler("/api/login", [](const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& cb) {
        AuthController::login(req, std::move(cb));
    }, {Post});

    app().registerHandler("/api/admin/usuarios", [](const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& cb) {
        AdminController::listarUsuarios(req, std::move(cb));
    }, {Get});

    app().registerHandler("/api/admin/crear", [](const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& cb) {
        AdminController::crearUsuario(req, std::move(cb));
    }, {Post});

    app().registerHandler("/api/admin/borrar", [](const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& cb) {
        AdminController::borrarUsuario(req, std::move(cb));
    }, {Post});


	// ... rutas de admin ...

    // --- RUTAS DE EXÁMENES ---
    
    // Listar Pruebas (GET)
    app().registerHandler("/api/pruebas", [](const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& cb) {
        ExamController::getPruebas(req, std::move(cb));
    }, {Get});

    // Obtener Preguntas (GET)
    app().registerHandler("/api/preguntas", [](const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& cb) {
        ExamController::getPreguntas(req, std::move(cb));
    }, {Get});

    // Calificar (POST)
    app().registerHandler("/api/calificar", [](const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& cb) {
        ExamController::calificar(req, std::move(cb));
    }, {Post});

    LOG_INFO << "--- SISTEMA REINICIADO Y LISTO ---";
    app().run();
    return 0;
}