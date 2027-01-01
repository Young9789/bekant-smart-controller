#include <ESPmDNS.h>
#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"
#include "page.h"

WebServer server(80);
String address;
bool locked=false;
uint32_t retryAt=0;

void sendState(){
  char json[300];
  snprintf(json,sizeof(json),
    "{\"device\":\"BEKANT Smart Controller\",\"version\":\"0.3.1\",\"simulation\":true,"
    "\"height\":%d,\"unit\":\"mm\",\"memory1\":%d,\"memory2\":%d,\"target\":%d,\"status\":\"%s\"}",
    height,preset[0],preset[1],target,status.c_str());
  server.sendHeader("Cache-Control","no-store");
  server.send(200,"application/json",json);
}

void command(int action){
  // Browser requests must originate from the controller page.
  String host=server.hostHeader();
  host.toLowerCase();
  if(host.endsWith(":80")) host.remove(host.length()-3);
  if(server.header("X-Desk")!="sim" || (host!=address && host!="bekant.local") ||
     (server.hasHeader("Origin") && server.header("Origin")!="http://"+host)){
    server.send(403,"text/plain","Use the device IP or bekant.local and X-Desk: sim");
    return;
  }
  bool held=false;
  for(auto &key:b) held |= key.down || key.raw;
  if(action==0){
    target=0; locked=held; status="STOP";
  }else if(held || locked){
    server.send(409,"text/plain","Release physical buttons");
    return;
  }else if(action==1 || action==-1){
    target=0;
    height=constrain(height+action*5,650,1250);
    status="STEP";
  }else{
    target=preset[action-2];
    status=action==2?"M1 RECALL":"M2 RECALL";
  }
  draw();
  sendState();
}

void startNetwork(){
  const char* headers[]={"Origin","X-Desk"};
  server.collectHeaders(headers,2);
  server.on("/",HTTP_GET,[]{
    server.sendHeader("X-Frame-Options","DENY");
    server.send_P(200,"text/html; charset=utf-8",page);
  });
  server.on("/api/status",HTTP_GET,sendState);
  server.on("/api/presets",HTTP_GET,[]{
    String data=String("{\"unit\":\"mm\",\"memory1\":")+preset[0]+",\"memory2\":"+preset[1]+"}";
    server.send(200,"application/json",data);
  });
  server.on("/api/up",HTTP_POST,[]{command(1);});
  server.on("/api/down",HTTP_POST,[]{command(-1);});
  server.on("/api/stop",HTTP_POST,[]{command(0);});
  server.on("/api/memory/1",HTTP_POST,[]{command(2);});
  server.on("/api/memory/2",HTTP_POST,[]{command(3);});
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_NAME,WIFI_PASSWORD);
  retryAt=millis();
}

bool mdnsReady=false;
uint32_t mdnsAttempt=0;
void stopName(){
  if(mdnsReady) MDNS.end();
  mdnsReady=false;
}
void publishName(){
  mdnsAttempt=millis();
  if(MDNS.begin("bekant")){
    if(MDNS.addService("http","tcp",80)){
      mdnsReady=true;
      Serial.println("http://bekant.local/");
      return;
    }
    MDNS.end();
  }
  Serial.println("mDNS failed; use OLED IP. Retrying in 15 seconds.");
}

void networkTick(){
  if(WiFi.status()!=WL_CONNECTED){
    if(address.length()){
      stopName(); server.stop(); address=""; draw();
    }
    if(millis()-retryAt>=30000){
      retryAt=millis(); WiFi.reconnect();
    }
    return;
  }
  String ip=WiFi.localIP().toString();
  if(ip=="0.0.0.0") return;
  if(ip!=address){
    if(address.length()) {stopName(); server.stop();}
    address=ip; server.begin();
    Serial.println("http://"+address);
    draw();
    publishName();
  }else if(!mdnsReady && millis()-mdnsAttempt>=15000){
    publishName();
  }
  server.handleClient();
}
