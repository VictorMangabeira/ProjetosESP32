#include <WiFi.h>
#include <WebServer.h>

//Nome e senha do ponto de acesso
const char* ssid = "IoT01-Senac-Victor";
const char* password = "12345678";

//Definindo  o pino LED
const int ledVermelho = 14;
const int ledVerde = 33;

//Criar um servidor web na porta 80
WebServer server(80);

//Página HTML que vai ser exibida nesse servidor
//O * onclick * e quando o usuario clica no botão, O * "location.href-'/liga'" * e para onde o click vai mandar/ onde esta a referencia
String htmlPage = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-br">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Controlando LED</title>
    <style>
        body
        {
            margin: 0;
            padding: 20px;
            font-family: Arial, Helvetica, sans-serif;
            background-color: #0f172a;
            color: #e5e7eb;
            text-align: center;
        }

        h1
        {
            color: #60a5fa;
        }

        h2
        {
            color: #fff;
        }

        p
        {
            color: #cbd5e1;
            margin-bottom:  30px;
        }

        button
        {
            color: #fff;
            border: none;
            padding: 14px 24px;
            margin: 8px;
            border-radius: 8px;
            font-size: 16px;
            width: 100%;
            max-width: 220px;
        }

        .btn-liga
        {
            background-color: #16a34a;
        }

        .btn-desliga
        {
            background-color: #dc2626;
        }

        .ledVermelho
        {
            color: #dc2626;
        }

        .ledVerde
        {
            color: #16a34a;
        }
    </style>
</head>
<body>
    <h1>Turma de IoT01 - Senac L13</h1>
    <p>Você esta conectado ao Servidor de <strong>Victor</strong></p>
    <h3 class="ledVermelho">Ligar LED Vermelho </h3>
    <button onclick="location.href='/ligaVermelho'" class="btn-liga">Ligar ✅</button>
    <button onclick="location.href='/desligaVermelho'" class="btn-desliga">Desligar ⛔</button>
    <br>
    <h3 class="ledVerde" >Ligar LED Verde</h3> 
    <button onclick="location.href='/ligaVerde'" class="btn-liga">Ligar ✅</button>
    <button onclick="location.href='/desligaVerde'" class="btn-desliga">Desligar ⛔</button>
</body>
</html>
)rawliteral";

//Servidor que vai direcionar a página
void handleRoot()
{
  //200 deu certo, como vai abrir texte/html, na pagina configurada htmlPage
  server.send(200, "text/html", htmlPage);
}

// Função para ligar o led Vermelho
void handleledOnVermelho()
{
  digitalWrite(ledVermelho, HIGH);
  server.send(200, "text/html", htmlPage);
}

// Função para desligar o led Vermelho
void handleledOffVermelho()
{
  digitalWrite(ledVermelho, LOW);
  server.send(200, "text/html", htmlPage);
}

// Função para ligar o led Verde
void handleledOnVerde()
{
  digitalWrite(ledVerde, HIGH);
  server.send(200, "text/html", htmlPage);
}

// Função para desligar o led Verde
void handleledOffVerde()
{
  digitalWrite(ledVerde, LOW);
  server.send(200, "text/html", htmlPage);
}



void setup() {
  Serial.begin(115200);
  Serial.println("Configurando Access Point");

  //Inicia o Ponto de Acesso
  WiFi.softAP(ssid, password);

  //Exibir o IP do ESP32
  Serial.print("IP do ESP32:");
  Serial.println(WiFi.softAPIP());

  //Definir a rota em que a nossa página vai ser exibida (/)
  server.on("/", handleRoot);
  //rota de ligar o led
  server.on("/ligaVermelho", handleledOnVermelho);
  server.on("/desligaVermelho", handleledOffVermelho);
  //rota do led verde
  server.on("/ligaVerde", handleledOnVerde);
  server.on("/desligaVerde", handleledOffVerde);

  //iniciar o servidor
  server.begin();
  Serial.println("Servidor web iniciado!"); 

  //Definindo o pino do led
  pinMode(ledVermelho, OUTPUT);
  pinMode(ledVerde, OUTPUT);
 
}


void loop()
{
  //configuração que mantem o servidor ativo
  server.handleClient();
}