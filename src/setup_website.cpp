#include <WebServer.h>
#include <WiFi.h>
#include "setup_website.h"

WebServer server(80);

bool is_running = false;

const char index_html[] PROGMEM = R"rawliteral(
    <!DOCTYPE html>
    <html>
        <head>
            <meta charset="UTF-8">
            <title>Weather station info</title>
            <script src="https://cdnjs.cloudflare.com/ajax/libs/Chart.js/2.9.4/Chart.js"></script>
        </head>
        <body>
            <h1>Example data, for now ;)</h1>
            <canvas id="temperatureChart" style="width: 100%; max-width: 700px;"></canvas>
            <canvas id="humidityChart" style="width: 100%; max-width: 700px;"></canvas>
            <script>
                function formatTimeHHMM(date = new Date()){
                    const hh = String(date.getHours()).padStart(2, "0");
                    const mm = String(date.getMinutes()).padStart(2, "0");
                    return `${hh}:${mm}`;
                }
                
                function getLastMinutes(count, now = new Date()){
                    return Array.from({length: count}, (_, idx) => {
                        const offset = (count - 1 - idx) * 60 * 1000;
                        return formatTimeHHMM(new Date(now.getTime() - offset));
                    });
                }

                const temperatureValues = [7.24,7.12,7.19,7.20,7.16,7.14,7.20,7.17,7.22,7.25,7.24];
                const humidityValues = [53.2,53,52.8,53.1,53.4,53.5,53.4,53.2,53.1,53.6,54];
                const timeValues = getLastMinutes(temperatureValues.length);

                const temperatureChart = new Chart("temperatureChart", {
                type: "line",
                data: {
                    labels: timeValues,
                    datasets: [{
                    label: 'Temperature [°C]',
                    fill: false,
                    lineTension: 0.4,
                    backgroundColor: "rgba(255,0,0,1)",
                    borderColor: "rgba(255,0,0,0.1)",
                    pointBackgroundColor: "rgba(255,0,0,1)",
                    pointBorderColor: "rgba(0,0,0,1)",
                    data: temperatureValues
                    }]
                },
                options: {
                    legend: {
                        display: true,
                        text: 'Temperature [°C]'
                    },
                    scales: {
                        yAxes: [{ticks: {min: Math.floor(Math.min(...temperatureValues) * 0.95), max: Math.ceil(Math.max(...temperatureValues) * 1.05)}}],
                    }
                }
                });

                const humidityChart = new Chart("humidityChart", {
                    type: "line",
                    data: {
                        labels: timeValues,
                        datasets: [{
                            label: 'Humidity [%]',
                            fill: false,
                            lineTension: 0.4,
                            backgroundColor: "rgba(25,167,192,1)",
                            borderColor: "rgba(25,167,192,0.1)",
                            pointBackgroundColor: "rgba(25,167,192,1)",
                            pointBorderColor: "rgba(0,0,0,1)",
                            data: humidityValues
                        }],
                    },
                    options: {
                        legend: {
                            display: true,
                            text: 'Humidity [%]'
                        },
                        scales: {
                            yAxes: [{ticks: {min: Math.floor(Math.min(...humidityValues) * 0.95), max: Math.ceil(Math.max(...humidityValues) * 1.05)}}],
                        }
                    }
                });

                function pushContent(newTemperature, newHumidity, maxRange = 11){
                    const label = formatTimeHHMM(new Date());
                    
                    timeValues.push(label);
                    temperatureValues.push(newTemperature);
                    humidityValues.push(newHumidity);

                    if(timeValues.length > maxRange){
                        timeValues.shift();
                        temperatureValues.shift();
                        humidityValues.shift();
                    }
                    
                    temperatureChart.update();
                    humidityChart.update();
                }

                async function fetchAndPushTelemetry(){
                    try{
                        const res = await fetch("api/telemetry", {cache: "no-store"});
                        if(!res.ok) return;

                        const data = await res.json();
                        pushContent(Number(data.temperature), Number(data.humidity));
                    } catch(err){
                        console.error("Telemetry fetch error", err); 
                    }
                }

                function startMinutePolling(){
                    const now = new Date();
                    const msToFullMinute = (60 - now.getSeconds()) * 1000 - now.getMilliseconds();

                    setTimeout(() => {
                        fetchAndPushTelemetry();
                        setInterval(fetchAndPushTelemetry, 60 * 1000);
                    }, msToFullMinute);
                }
                
                startMinutePolling();
            </script>
        </body>
    </html>
)rawliteral";

struct Telemetry_Sample
{
    float temperature;
    float humidity;
    uint32_t epoch_sec;
};

Telemetry_Sample read_telemetry_mock()
{
    static float temp = 7.2f;
    static float hum = 53.3f;

    int temp_deviation = (int)random(-4,5);
    int hum_deviation = (int)random(-3,4);

    temp = constrain(temp + temp_deviation * 0.01f, 7.0f, 7.4f);
    hum = constrain(hum + hum_deviation * 0.1f, 52.0f, 54.5f);

    return {temp, hum, 0};
}

static void handle_root()
{
    server.send(200, "text/html", index_html);
}

static void handle_api_telemetry()
{
    Telemetry_Sample sample = read_telemetry_mock();

    char payload [128];
    snprintf(
        payload,
        sizeof(payload),
        "{\"temperature\":%.2f, \"humidity\":%.1f,\"ts\":%lu}",
        sample.temperature,
        sample.humidity,
        (unsigned long)sample.epoch_sec
    );

    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json",payload);
}

void activate_server()
{
    Serial.println("Activating web server...");
    server.on("/", handle_root);
    server.on("/api/telemetry", HTTP_GET, handle_api_telemetry);
    server.begin();
    is_running = true;
    Serial.println("Activated!");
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