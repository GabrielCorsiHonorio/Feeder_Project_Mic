#include "Request.hpp"

const char* serverToolsGetTime = "https://feeder-pet.vercel.app/api/hub?action=time";

String httpGETRequest(const char* serverName) {
  HTTPClient http;
  http.begin(serverName);
  int httpResponseCode = http.GET();
  String payload = "{}";
  if (httpResponseCode > 0) payload = http.getString();
  http.end();
  return payload;
}