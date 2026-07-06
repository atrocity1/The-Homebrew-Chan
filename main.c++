#include "crow.h"
#include <iostream>


using namespace crow;
int main(){
    SimpleApp app;
    CROW_ROUTE(app, "/")([](){
        return crow::mustache::load("home.html").render();
    });
    CROW_ROUTE(app, "/b/")([](){
        return crow::mustache::load("b.html").render();
    });
    CROW_ROUTE(app, "/")([](){
        return crow::mustache::load("index.html").render();
    });
    
}