#include "crow.h"
#include <iostream>


using namespace crow;
int main(){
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
    
}