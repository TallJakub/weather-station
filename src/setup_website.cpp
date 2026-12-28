#include <WebServer.h>
#include <WiFi.h>
#include "setup_website.h"

WebServer server(80);

bool is_running = false;

const char index_html[] PROGMEM = R"rawliteral(
    <!DOCTYPE html>
    <html>
        <head>
            <title>Weather station info</title>
        </head>
        <body>
            <h1>Hello world!</h1>
        </body>
    </html>
)rawliteral";

static void handle_root()
{
    server.send(200, "text/html", index_html);
}

void activate_server()
{
    server.on("/", handle_root);
    server.begin();
    is_running = true;
}

void handle_server()
{
    if(!is_running)
    {
        return;
    }
    server.handleClient();
}

void setup_server()
{
    if(WiFi.status() != WL_CONNECTED || is_running == true)
    {
        return;
    }

    activate_server();
}