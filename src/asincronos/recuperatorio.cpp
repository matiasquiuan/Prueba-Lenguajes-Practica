#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "CESJT";
const char* password = "itisjtsmg";

#define VERDE 0
#define AMARILLO 1
#define ROJO 2

AsyncWebServer server(80);

String estado;
String color;
String refresh;
int cant_autos=0;
bool bloqueo=false;
int t_ant1=0;
int t_ant2=0;
bool led_est;
int tiempo=10;

const char pagina_template[] PROGMEM = R"rawliteral( 
<!DOCTYPE html>
<html>
    <head>
        <meta https-equiv="refresh" content="_REFRESH_">
        <meta charset="utf-8">
        <title>pagina web</title>
        <style>
            .title{font-family: 'arial';font-size:32px;text-align: center;}    
            body{background-color: lightgray;}
            button{width:120px;height:45px;border: black 2px solid;border-radius: 25px;}
            .boton1{background-color: green;}
            .boton2{background-color: blue;}
            .boton3{background-color: grey;}
            .boton4{background-color: red;}
            .display{background-color: _FONDO_DIV_;}
        </style>
    </head>
    <body>
        <h1 class="title"><b>CONTROL DE ESTACIONAMIENTO</b></h1>
        <p>
            <a href="/ingreso"><button class="boton1">Ingreso</button></a>
            <a href="/egreso"><button class="boton2">Egreso</button></a>
            <a href="/reiniciar"><button class="boton3">Reiniciar</button></a>
            <a href="/bloquear"><button class="boton4">Bloquear</button></a>
        </p>
        <div class="display">
            <span>Vehiculos: _VEHICULOS_/10</span>
            <span>Lugares disponibles: _LUGARES_</span>
            <span>Estado: _ESTADO_</span>
            <span>BLOQUEADO: _TIEMPO_s</span>
        </div>
    </body>    
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(VERDE, OUTPUT);
  pinMode(AMARILLO, OUTPUT);
  pinMode(ROJO, OUTPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {

    String pagina=pagina_template;//creamos la copia de la pagina
    int lugares=10-cant_autos;//calculamos los lugares libres

    //mostramos todo
    pagina.replace("_ESTADO_", estado);
    pagina.replace("_VEHICULOS_", cant_autos);
    pagina.replace("_LUGARES_", lugares);
    
    pagina.replace("_FONDO_DIV_", color);
    pagina.replace("_TIEMPO_", tiempo);
    pagina.replace("_REFRESH_", refresh);

    request->send(200, "text/html", pagina);
  });



  server.on("/ingreso", HTTP_GET, [](AsyncWebServerRequest *request) {
    // lo que haga el botón
    if(bloqueo==false){//si el bloqueo es falso 
        cant_autos++;//se permiten los autos
    }
    request->redirect("/");
  });




  server.on("/egreso", HTTP_GET, [](AsyncWebServerRequest *request) {
    // lo que haga el botón
    cant_autos--;//si salen autos se restan del total
    request->redirect("/");
  });




  server.on("/reiniciar", HTTP_GET, [](AsyncWebServerRequest *request) {
    // si se reinicia:
    tiempo=0; //se reinicia el timepo
    bloqueo=false; //se saca el bloqueo
    refresh=""; //y se deja de refrescar la pagina
    request->redirect("/");
  });




  server.on("/bloquear", HTTP_GET, [](AsyncWebServerRequest *request) {
    // si se bloquea
    bloqueo=true; //se activa el bloqueo
    refresh="1"; //se reinicia la pagina cada 1 seg
    tiempo=10; //se establece el tiempo a 10seg
    request->redirect("/");
  });



  server.begin();
}

void loop() {


    if(cant_autos<=6){//si la cantidad de autos es de 0 a 6
        digitalWrite(VERDE, HIGH);//prendemos el led verde
        digitalWrite(AMARILLO, LOW);
        digitalWrite(ROJO, LOW);
        estado="DISPONIBLE";
        color="green";
    }


    
    if(cant_autos>=7 && cant_autos<=9){//si la cantidad de autos es de 7 a 9
        digitalWrite(VERDE, LOW);
        digitalWrite(AMARILLO, HIGH);
        digitalWrite(ROJO, LOW);
        estado="CASI LLENO";
        color="yellow";
    }



    if(cant_autos==10){//si la cantidad de autos es de 10
        digitalWrite(VERDE, LOW);
        digitalWrite(AMARILLO, LOW);
        digitalWrite(ROJO, HIGH);
        estado="COMPLETO";
        color="red";
    }


    if(bloqueo==true){//si esta el bloqueo activo

        if(millis()-t_ant1>=1000){//contamos cada 1 segundo
            t_ant1=millis();
            tiempo--;//le restamos 1 (empieza en 10 por lo que se hace la cuenta regresiva)
            if(tiempo==0){//cuando llegue a 0
                refresh="";//dejamos de refrescar
                bloqueo=false;//sacamos el bloqueo
            }
        }

        if(millis()-t_ant2>=500){//hacemos que parpadee
            t_ant2=millis();
            led_est=!led_est;
            digitalWrite(ROJO, led_est);
        }
    }
}