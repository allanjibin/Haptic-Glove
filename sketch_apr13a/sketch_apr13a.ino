#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// --- 1. YOUR NETWORK ---
const char* ssid = "Alan's CMF";        // REPLACE WITH YOUR WIFI NAME
const char* password = "alan0007"; // REPLACE WITH YOUR WIFI PASSWORD
const char* aws_endpoint = "a2jq0szj9t2zvn-ats.iot.ap-southeast-2.amazonaws.com";

// --- 2. YOUR AWS KEYS ---
// Right-click your downloaded files, select "Open with -> Notepad", and paste the text below.

// Paste the Amazon Root CA 1 text here:
static const char AWS_CERT_CA[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDQTCCAimgAwIBAgITBmyfz5m/jAo54vB4ikPmljZbyjANBgkqhkiG9w0BAQsF
ADA5MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6
b24gUm9vdCBDQSAxMB4XDTE1MDUyNjAwMDAwMFoXDTM4MDExNzAwMDAwMFowOTEL
MAkGA1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJv
b3QgQ0EgMTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALJ4gHHKeNXj
ca9HgFB0fW7Y14h29Jlo91ghYPl0hAEvrAIthtOgQ3pOsqTQNroBvo3bSMgHFzZM
9O6II8c+6zf1tRn4SWiw3te5djgdYZ6k/oI2peVKVuRF4fn9tBb6dNqcmzU5L/qw
IFAGbHrQgLKm+a/sRxmPUDgH3KKHOVj4utWp+UhnMJbulHheb4mjUcAwhmahRWa6
VOujw5H5SNz/0egwLX0tdHA114gk957EWW67c4cX8jJGKLhD+rcdqsq08p8kDi1L
93FcXmn/6pUCyziKrlA4b9v7LWIbxcceVOF34GfID5yHI9Y/QCB/IIDEgEw+OyQm
jgSubJrIqg0CAwEAAaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMC
AYYwHQYDVR0OBBYEFIQYzIU07LwMlJQuCFmcx7IQTgoIMA0GCSqGSIb3DQEBCwUA
A4IBAQCY8jdaQZChGsV2USggNiMOruYou6r4lK5IpDB/G/wkjUu0yKGX9rbxenDI
U5PMCCjjmCXPI6T53iHTfIUJrU6adTrCC2qJeHZERxhlbI1Bjjt/msv0tadQ1wUs
N+gDS63pYaACbvXy8MWy7Vu33PqUXHeeE6V/Uq2V8viTO96LXFvKWlJbYK8U90vv
o/ufQJVtMVT8QtPHRh8jrdkPSHCa2XV4cdFyQzR1bldZwgJcJmApzyMZFo6IQ6XU
5MsI+yMRQ+hDKXJioaldXgjUkK642M4UwtBV8ob2xJNDd2ZhwLnoQdeXeGADbkpy
rqXRfboQnoZsG4q5WTP468SQvvG5
-----END CERTIFICATE-----
)EOF";

// Paste the Device Certificate (...pem.crt) text here:
static const char AWS_CERT_CRT[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDWTCCAkGgAwIBAgIUS/7dKaeKv57pM4Hs66yZ1nc33fIwDQYJKoZIhvcNAQEL
BQAwTTFLMEkGA1UECwxCQW1hem9uIFdlYiBTZXJ2aWNlcyBPPUFtYXpvbi5jb20g
SW5jLiBMPVNlYXR0bGUgU1Q9V2FzaGluZ3RvbiBDPVVTMB4XDTI2MDQxMzE0NDc0
NloXDTQ5MTIzMTIzNTk1OVowHjEcMBoGA1UEAwwTQVdTIElvVCBDZXJ0aWZpY2F0
ZTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAMgaNU+k0kEsAcitkdXk
ZeR2B6bMm6YIcSiSOoJPmDRnqtswvXAUN7rn641TJlKfvQm1FQ/gTUbckSdpXPCD
EMp+XMsSMxT5ZzmgW+bq0hvQZNzj+PYzUQgPJ7I9iW8hAqpagwG5LT10ZbqWcGUE
IUh1/qEYq80nZjLhEBqKgbSQNuFP5GINWi4dCt7WT9tQkGwcMTjZpIm7DF6izXIx
pDHo1+mRCCBjlKrTM+/syNXPvaP4vtkTn0hXsbq2GUyCNEYxl94eIoWYE2nGcDFs
8bsrqueDUt30AoT6D8lMo5uwY4oBx4FahupFOZ835SikAWF/qHW8PsIcInXYtJVn
9hkCAwEAAaNgMF4wHwYDVR0jBBgwFoAUlsxVzmHAjwjwv8TblRol0qhN1tMwHQYD
VR0OBBYEFKz+bXICOvxiSPoRwaK3H8Teh1vuMAwGA1UdEwEB/wQCMAAwDgYDVR0P
AQH/BAQDAgeAMA0GCSqGSIb3DQEBCwUAA4IBAQC3Xznt0NUc94URiIL0b3wTC7mS
C8Zd1/jPYLfUFLoCUf3nkIE9T+GY4IbDHH8Yeg5tKOOGmK/UkX9NWAzMWF111LuF
DMCY4lcbQB74JsTsZNyh2N1KUunYNteeN8vSW/2YrEIaSJbu4wDJMlWqBB0yr6k6
TkyONmggrC8FCH+0ijWc6CyC11U/h+rSVy/rTHDzZ/dcyNOhXXXBiJfytWhnRnQz
pTl4poMpEqfeYIWo7As5TuspAs5FTjqGBse0ZAu5lXdAl8U+oPYade8WSE0zVu/n
jk7vtfIzDB4tyVoP8BiixY/G8p5XziLjGmze0oazMVSPoG5lPmcx8JAV25cr
-----END CERTIFICATE-----

)EOF";

// Paste the Private Key (...private.pem.key) text here:
static const char AWS_CERT_PRIVATE[] PROGMEM = R"EOF(
-----BEGIN RSA PRIVATE KEY-----
MIIEowIBAAKCAQEAyBo1T6TSQSwByK2R1eRl5HYHpsybpghxKJI6gk+YNGeq2zC9
cBQ3uufrjVMmUp+9CbUVD+BNRtyRJ2lc8IMQyn5cyxIzFPlnOaBb5urSG9Bk3OP4
9jNRCA8nsj2JbyECqlqDAbktPXRlupZwZQQhSHX+oRirzSdmMuEQGoqBtJA24U/k
Yg1aLh0K3tZP21CQbBwxONmkibsMXqLNcjGkMejX6ZEIIGOUqtMz7+zI1c+9o/i+
2ROfSFexurYZTII0RjGX3h4ihZgTacZwMWzxuyuq54NS3fQChPoPyUyjm7BjigHH
gVqG6kU5nzflKKQBYX+odbw+whwiddi0lWf2GQIDAQABAoIBAAlues7LNQHPYjIk
RDhxsH/JNGkfQcLcqQDBi7Jyr/jgXgRA0t0ChvHvVoHtxmOkldNsTpbV+q55XPof
lDrd4p+4vwTvUasOalgj/9DthoO7GdXzhNuN5abcmAFltyGey7Jd28jsAn7gCp91
0cxhGnSA40SSlh5wWffR9eFaX+yzvhndWL8+tXRJ5cxDAH3tNgJKHNDlrXgfCNHE
F8+dVMHF0v7wWpBA4k/mxMwVOMmbiZ2nsSjW9EHixCL/ik7TUA1A/s+3WU4JL4Cg
NwN3vJLw9S5qLm7qc4LjGFIXtVfDeuvBOF3vSopGNCQmNWq7EagB4GnFrojPyNlE
9J4XTBECgYEA6WGY5GOq4yfq5EIQE4Al81Mi1SYI6rWTyVDyqstRBS98EXXU9VnO
xeG2INNQ07/vaajlA+xSlZMC63X9KXtqR0SAZCHwJ7uP6SDpT/pUtXtKsSPc+Pm+
5q+gMZplD/BUZbOlWHXUDEaBNqxm/09tWQXlMntHFHGJtt4AvEx86PUCgYEA237u
judOxAPYo5MDANulmua97gPbYujpxhhNoeOHqnAFHjxtodma+fspx4rUvL6qRnTL
ZVqi8kSenS6fIys1sCEuQS9HgNk9feu8a5MbNyNTalwxLctFkL3Y5crKHsbjb1sy
kmtwj49mVCLv7c86cBRerF+OlRlvD5kFJV1lMhUCgYAPr7ysFTrmO8ehAgO8m89x
NHRR6VWOGRhO3r8A1dujQpbPQaFHwHqSeGJagHmdUfhQnMaP5fGDFjeLBgo3IJF7
KtKKaHGQ6h15KPolowjQjfHuSB/RKFA5hzJ4Qw1p7dhuYY3KjVjsXkzPFPVzUa5i
3m+SXhDgAeWkwfVAss9uhQKBgF7FoqlvNDIsWvjdvBk9vXZxlKZVYf+GA5I14ic5
P9WWgo84ljmg5Gp1SOfQiORqCslbGotLpDmo6TeC7tFXkdnXqcoZaO04X3WkOHnW
TZT0Gss8vTtBnmrNnf4yHi1FwOPO47oWy8Ygq5U+dIwgwuGr2ejhZYX5MlvwvSkR
92S1AoGBAKvXS6ZCdnAo++H5sQD3a23HX7f9cBKPGbLNiD2qRNPtLhka4oFwWk30
DlXisrYl0KYs90hE4udsbAdqDMcmZP84CbqWk2SS/+mXFMX1nY7ls1RyPNOaFeLJ
e5cAtQVqv7oJp5NLXvZoUK/3yWnZBhY/Wxi2x0/Zn73KPwhX2NhH
-----END RSA PRIVATE KEY-----

)EOF";

// --- 3. HARDWARE & CLOUD SETUP ---
WiFiClientSecure net = WiFiClientSecure();
PubSubClient client(net);

const int THRESHOLD = 3400; // Your calibrated threshold
unsigned long lastPublishTime = 0;
String lastGesture = "";

void setup() {
  Serial.begin(115200);
  
  // Connect to WiFi
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi Connected!");
  
  // Configure AWS Security
  net.setCACert(AWS_CERT_CA);
  net.setCertificate(AWS_CERT_CRT);
  net.setPrivateKey(AWS_CERT_PRIVATE);
  
  // Connect to AWS
  client.setServer(aws_endpoint, 8883);
  Serial.print("Connecting to AWS IoT");
  while (!client.connect("SignLanguageGlove")) { 
    delay(1000); 
    Serial.print("."); 
  }
  Serial.println("\nConnected to AWS successfully!");
}

void loop() {
  client.loop(); // Keep cloud connection alive
  
  // Read sensors (Using Pin 34 as your perfectly tuned index finger)
  int indexVal = analogRead(34);
  bool indexStraight = indexVal > THRESHOLD;
  
  String currentGesture = "";
  
  // Simple Logic Test
  if (indexStraight) {
    currentGesture = "Hello"; // Finger straight
  } else {
    currentGesture = "Fist";  // Finger bent
  }
  
  // Only send a message if the gesture CHANGED, and wait at least 1 second between messages
  if (currentGesture != lastGesture && millis() - lastPublishTime > 1000) {
    
    // Create the JSON payload AWS expects
    String jsonPayload = "{\"gesture\": \"" + currentGesture + "\"}";
    
    // Publish to the cloud topic "glove/data"
    client.publish("glove/data", jsonPayload.c_str()); 
    Serial.println("Sent to Cloud: " + jsonPayload);
    
    lastGesture = currentGesture;
    lastPublishTime = millis();
  }
}