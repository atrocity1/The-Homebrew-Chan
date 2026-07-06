#include "crow.h"
#include <iostream>
#include <sqlite3.h>

void registPost(const std::string& message);

using namespace crow;
int main(){
    crow::mustache::set_base(".");
    SimpleApp app;
    CROW_ROUTE(app, "/home")([](){
        return crow::mustache::load("home.html").render();
    });
    CROW_ROUTE(app, "/rules")([](){
        return crow::mustache::load("rules.html").render();
    });
    CROW_ROUTE(app, "/tech")([](){
        return crow::mustache::load("tech.html").render();
    });
    CROW_ROUTE(app, "/b")([](){
        return crow::mustache::load("b.html").render();
    });
    CROW_ROUTE(app, "/post").methods(crow::HTTPMethod::POST)([](const crow::request& req){
        crow::query_string params(req.body);
        std::string msg = params.get("message");

        if (!msg.empty())
        {
            registPost(msg);
        }
        crow::response res;
        res.code = 302;
        res.set_header("Location", "/b");
        return res;
    });
    app.port(8080).multithreaded().run();
}

void registPost(const std::string& message){
    sqlite3* db;
    sqlite3_stmt* stmt;

    if (sqlite3_open("chan.db", &db) == SQLITE_OK)
    {
        const char* sql = "INSERT INTO posts (message) VALUES (?);";
        sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
        sqlite3_bind_text(stmt, 1, message.c_str(), -1, SQLITE_STATIC);
        sqlite3_step(stmt);

        sqlite3_finalize(stmt);
        sqlite3_close(db);
    }
    

}