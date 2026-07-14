#include "defs.h"
/////////////////////////////////////////////////////////////////////////////////API
/// CODE
////////////////////////////////////////////////////////////////////////////////////
bool authenticateRequest() {
  IPAddress clientIP = config_server.client().remoteIP();

  if (!isLoggedIn || storeIP != clientIP) {
    config_server.send(
        401, "application/json",
        "{\"Flag\":false,\"Message\":\"Login again..\",\"Data\":null}");
    return false;
  }
  // Authorization header required
  if (!config_server.hasHeader("Authorization")) {
    config_server.send(
        401, "application/json",
        "{\"Flag\":false,\"Message\":\"TOKEN_REQUIRED\",\"Data\":null}");
    return false;
  }

  String auth = config_server.header("Authorization");

  if (!auth.startsWith("Bearer ")) {
    config_server.send(
        401, "application/json",
        "{\"Flag\":false,\"Message\":\"INVALID_TOKEN_FORMAT\",\"Data\":null}");
    return false;
  }

  String token = auth.substring(7);

  if (token != tokenToString()) {
    config_server.send(
        401, "application/json",
        "{\"Flag\":false,\"Message\":\"INVALID_TOKEN\",\"Data\":null}");
    return false;
  }

  if (tokenExpiresIn() == 0) {
    config_server.send(
        401, "application/json",
        "{\"Flag\":false,\"Message\":\"TOKEN_EXPIRED\",\"Data\":null}");
    return false;
  }

  return true;
}
void config_Server_setup() {
  // config_server.on("/", handleRoot);
  // config_server.on("/", HTTP_GET, handleRoot);
  // config_server.on("/submit", handleSubmit);
  // config_server.on("/hkrp_symbol.jpg", HTTP_GET, handleImageRequest);
  // config_server.on("/Protected", HTTP_GET, handleProtected);
  config_server.on("/", HTTP_GET, handleRoot);
  config_server.on("/STNFO", handlestoragecontain);
  config_server.on("/api/login", HTTP_POST, handleLogin1);
  config_server.on("/api/login1", HTTP_POST, handleLoginapi);
  // config_server.on("/download", HTTP_GET, handleDownload);
  config_server.on("/api/auth/status", HTTP_GET, handleValidateToken);
  config_server.on("/api/config/isp", HTTP_ANY, handleSimApi);
  config_server.on("/api/config/remote-server", HTTP_ANY, handleRemoteServer);
  config_server.on("/api/config/mqtt-server", HTTP_ANY, handleMqttServer);
  config_server.on("/write.html", HTTP_POST, handleWriteCertificate);
  // uuid api
  config_server.on("/api/parameter", HTTP_GET, handleGetUUIDTable);
  config_server.on("/api/config/parameters", HTTP_ANY, handleParametersAPI);
  // req and netfile api
  config_server.on("/api/config/inverter-communication", HTTP_ANY,
                   handleINVCONFG);

  config_server.on("/api/device/broker/connect", HTTP_POST,
                   handleStartConnectionProcess);
  config_server.on("/api/device/broker/status", HTTP_GET, handleBrokerStatus);
  // certificate upload api
  config_server.on("/api/device/config/update", HTTP_ANY, handleCredential);
  // config_server.on("/Login", HTTP_GET, handleRoot); // FIX: Handle GET /Login
  // config_server.on("/Login", HTTP_POST, handleLogin);
  config_server.on("/SysInfo", HTTP_GET, handleSysInfo);
  config_server.on("/Logout", HTTP_GET, handleLogout);
  config_server.on("/INVCONFG", handleuuid);
  // backfill api
  config_server.on("/api/history", HTTP_GET, handleHistory);

#ifndef EN_DLMS_ACCESS
  // Serial.println("in config server setup");
  config_server.on("/submitINVCONFG", HTTP_POST, handleSubmit);
  config_server.on("/STATUS", HTTP_GET, handleinvertor_status);
  config_server.on("/FAULT1", HTTP_GET, handlefault_status1);
  config_server.on("/FAULT2", HTTP_GET, handlefault_status2);
  config_server.on("/FAULT3", HTTP_GET, handlefault_status3);
  config_server.on("/FAULT4", HTTP_GET, handlefault_status4);
  config_server.on("/FAULT5", HTTP_GET, handlefault_status5);

  config_server.on("/STATUS", handleinvertorstatus);
  config_server.on("/FAULT1", handlefault1);
  config_server.on("/FAULT2", handlefault2);
  config_server.on("/FAULT3", handlefault3);
  config_server.on("/FAULT4", handlefault4);
  config_server.on("/FAULT5", handlefault5);

  //  config_server.on("/", handlefault5);
  config_server.on("/SaveReqId_inverter_status", HTTP_GET,
                   handleReqId_inverter_Status);
  config_server.on("/SaveReqIdFault1", HTTP_GET, handleReqIdSave1);
  config_server.on("/SaveReqIdFault2", HTTP_GET, handleReqIdSave2);
  config_server.on("/SaveReqIdFault3", HTTP_GET, handleReqIdSave3);
  config_server.on("/SaveReqIdFault4", HTTP_GET, handleReqIdSave4);
  config_server.on("/SaveReqIdFault5", HTTP_GET, handleReqIdSave5);

  config_server.on("/save", handleSave);
  config_server.on("/Save1", handlefaultSave1);
  config_server.on("/Save2", handlefaultSave2);
  config_server.on("/Save3", handlefaultSave3);
  config_server.on("/Save4", handlefaultSave4);
  config_server.on("/Save5", handlefaultSave5);
#endif
  // Serial.println("in config server");
  config_server.on("/sim/status", []() {
    config_server.send(200, "text/plain",
                       getFloatValue(SIM_ENABLE_COUNT) == 1 ? "on" : "off");
  });
  config_server.on("/sms/status", []() {
    config_server.send(200, "text/plain",
                       getFloatValue(SMS_ENABLE_COUNT) == 1 ? "on" : "off");
  });

  config_server.on("/RemoteSerConfig", handleModeSelection);
  config_server.on("/submit-ssl", HTTP_POST, handleSubmitSSL);

  config_server.on("/IntSerConfig", handlesim);
  config_server.on("/submit-sim", HTTP_POST, handleSubmitsim);
  //  config_server.on("/style.css", []()
  //            { config_server.send(200, "text/css", commoncss); });
  config_server.on("/restart", handleRestart);

  config_server.on("/sim/toggle", []() {
    String state = config_server.arg("state");
    if (state == "on") {

      setFloatValue(SIM_ENABLE_COUNT, 1);
      setFloatValue(DUAL_SIM_AUTO, 1);
    } else if (state == "off") {

      setFloatValue(SIM_ENABLE_COUNT, 0);
      setFloatValue(DUAL_SIM_AUTO, 0);
    } else {
      // //Serial.println("SIM DISABLED: Condition B");
      setFloatValue(SIM_ENABLE_COUNT, 0);
      setFloatValue(DUAL_SIM_AUTO, 0);
    }
    config_server.send(200, "text/plain", "OK");
  }); // working
  config_server.on("/status_info_update", HTTP_GET, handlestatusupadate);
  //  config_server.on("/", handle485Config);
  // config_server.on("/485", handle485Config);
  // config_server.on("/submit-rtu", HTTP_POST, handleFormSubmission);

  // config_server.on("/Save5", handlefaultSave5);

  // config_server.on(
  //     "/upload", HTTP_POST, []()
  //     { config_server.send(200, "text/plain", "Files uploaded
  //     successfully."); }, handleFileUpload);

  config_server.on(
      "/upload", HTTP_POST,
      []() {
        setFloatValue(SSL_CK, 1);
        setFloatValue(SSL_CC, 1);
        setFloatValue(SSL_CA, 1);
        config_server.send(200, "text/plain", "Files uploaded successfully.");
      },
      handleFileUpload);

  config_server.on("/list", HTTP_GET, []() {
    if (!mount("config")) {
      unmount();
      delay(100);
      mount("config");
    }
    File root = Spiffs.open("/");
    File file = root.openNextFile();
    String output = "[";
    while (file) {
      String filePath = String(file.name());
      // Serial.println("file found at path config:" + filePath);
      if (output != "[")
        output += ",";
      output += "{\"name\":\"" + String(file.name()) +
                "\",\"size\":" + String(file.size()) + "}";
      file = root.openNextFile();
    }
    if (getFloatValue(WINDBOND_DETECTED) == 1) {
      if (!mount("storage")) {
        unmount();
        delay(100);
        mount("storage");
      }
    } else {
      if (!mount("core")) {
        unmount();
        delay(100);
        mount("core");
      }
    }
    while (file) {
      String filePath = String(file.name());
      // Serial.println("file found at path:" + filePath);
      if (output != "[")
        output += ",";
      output += "{\"name\":\"" + String(file.name()) +
                "\",\"size\":" + String(file.size()) + "}";
      file = root.openNextFile();
    }
    output += "]";
    config_server.send(200, "application/json", output);
  });

  config_server.on("/download", HTTP_GET, []() {
    if (!config_server.hasArg("file")) {
      config_server.send(400, "text/plain", "Missing file argument");
      return;
    }
    String filename = config_server.arg("file");
    bool isConfigFile =
        filename == "/uuid.csv" || filename == "/req.csv" ||
        filename == "/dev.csv" || filename == "/net.csv" ||
        filename == "/rootCA.pem" || filename == "/client.pem" ||
        filename == "/key.pem" || filename == "/rootCA_1.pem" ||
        filename == "/client_1.pem" || filename == "/key_1.pem" ||
        filename == "/importconfig.csv" || filename == "/iconfig.csv" ||
        filename == "/configcrc.csv";

    if (isConfigFile) {
      if (!mount("config")) {
        unmount();
        delay(50);
        mount("config");
      }
    }
    //  else {
    //   if (!mount("core")) { unmount(); delay(50); mount("core"); }
    // }

    if (!Spiffs.exists(filename)) {
      config_server.send(404, "text/plain", "File not found: " + filename);
      return;
    }

    File file = Spiffs.open(filename, "r");

    // Remove leading "/" → browser cannot handle it
    String dlName = filename;
    if (dlName.startsWith("/"))
      dlName = dlName.substring(1);

    config_server.sendHeader("Content-Type", "application/octet-stream");
    config_server.sendHeader("Content-Disposition",
                             "attachment; filename=\"" + dlName + "\"");
    config_server.sendHeader("Connection", "close");

    config_server.streamFile(file, "application/octet-stream");
    file.close();

    // Optional: remount core as default
    // if (isConfigFile) {
    //   unmount();
    //   delay(50);
    //   mount("core");
    // }
  });

  config_server.on("/delete", HTTP_GET, []() {
    if (!config_server.hasArg("file")) {
      config_server.send(400, "text/plain", "Missing file argument");
      return;
    }
    String filename = config_server.arg("file");

    bool isConfigFile =
        filename == "/uuid.csv" || filename == "/req.csv" ||
        filename == "/dev.csv" || filename == "/net.csv" ||
        filename == "/rootCA.pem" || filename == "/client.pem" ||
        filename == "/key.pem" || filename == "/rootCA_1.pem" ||
        filename == "/client_1.pem" || filename == "/key_1.pem" ||
        filename == "/importconfig.csv" || filename == "/iconfig.csv" ||
        filename == "/configcrc.csv";

    if (isConfigFile) {
      if (!mount("config")) {
        unmount();
        delay(50);
        mount("config");
      }
    }
    // else {
    //   if (!mount("core")) { unmount(); delay(50); mount("core"); }
    // }

    if (!Spiffs.exists(filename)) {
      config_server.send(404, "text/plain", "File not found: " + filename);
      return;
    }

    Spiffs.remove(filename);

    config_server.send(200, "text/plain", "Deleted: " + filename);

    // if (isConfigFile) {
    //   unmount();
    //   delay(50);
    //   mount("core");
    // }
  });

  config_server.on("/storage", HTTP_GET, []() {
    size_t total = 0;
    size_t used = 0;
    Spiffs.getSize(total, used);

    uint32_t free1 = total - used;

    String json = "{";
    json += "\"total\":" + String(total) + ",";
    json += "\"used\":" + String(used) + ",";
    json += "\"free\":" + String(free1);
    json += "}";
    config_server.send(200, "application/json", json);
  });

  config_server.on("/UUIDSUB", handleuuid1);
  config_server.on("/submitUUIDSUB", HTTP_POST, handleSubmit1);
  config_server.on("/getUUIDTable", HTTP_GET, handleGetUUIDTable);
}
String generateSession() {
  String s = "";
  for (int i = 0; i < 16; i++) {
    s += String(random(0, 16), HEX);
  }
  return s;
}
void handleLogin1() {
  setFloatValue(LAST_QUERY, rtcSeconds);

  // Get raw JSON body
  String body = config_server.arg("plain");

  if (body.length() == 0) {
    config_server.send(
        400, "application/json",
        "{\"Flag\":false,\"Message\":\"No JSON Body\",\"Data\":null}");
    return;
  }

  // Create JSON buffer (v5 style)
  StaticJsonBuffer<200> jsonBuffer;
  JsonObject &root = jsonBuffer.parseObject(body);

  if (!root.success()) {
    config_server.send(400, "application/json",
                       "{\"Flag\":false,\"Message\":\"Required fields not "
                       "provided\",\"Data\":null}");
    return;
  }

  user = root["username"].as<String>();
  pass = root["password"].as<String>();

  IPAddress clientIP = config_server.client().remoteIP();

  if (user == LOGIN_USER && pass == LOGIN_PASS) {

    isLoggedIn = true;
    storeIP = clientIP;
    generateToken();
    setFloatValue(SECURITY_CHECK, 1);
    // Create response JSON
    StaticJsonBuffer<256> responseBuffer;
    JsonObject &response = responseBuffer.createObject();

    response["Flag"] = true;
    response["Message"] = "success";

    JsonObject &data = response.createNestedObject("Data");
    data["token"] = tokenToString();
    data["valid_for"] = TOKEN_VALID_SECONDS;

    String output;
    response.printTo(output);
    config_server.send(200, "application/json", output);
  } else if ((user == "secadmin_001") && (pass == "admin@123"))
  // if ((user == "secadmin_001") && (passw == "123"))
  //  if ((user == "bansee") && (passw == "123"))
  {
    isLoggedIn = true;
    setFloatValue(SECURITY_CHECK, 2);
    activeSession = generateSession();
    storeIP = clientIP;

    // 1 minute session
    sessionTimeout = millis() + 60000;
    logintime = millis();
    // Set cookie
    config_server.sendHeader("Set-Cookie",
                             "session=" + activeSession + "; HttpOnly; Path=/");

    // Redirect to /security
    // config_server.sendHeader("Location", "/security");

    StaticJsonBuffer<256> responseBuffer;
    JsonObject &response = responseBuffer.createObject();

    response["Flag"] = true;
    response["Message"] = "success";

    // JsonObject &data = response.createNestedObject("Data");
    // data["token"] = tokenToString();
    // data["valid_for"] = TOKEN_VALID_SECONDS;

    String output;
    response.printTo(output);
    config_server.send(200, "application/json", output);

    // config_server.send(303);

    // return;
  } else if ((user == "sysadmin_001") && (pass == "admin@123"))
  // if ((user == "secadmin_001") && (passw == "123"))
  //  if ((user == "bansee") && (passw == "123"))
  {
    isLoggedIn = true;
    setFloatValue(SECURITY_CHECK, 3);
    activeSession = generateSession();
    storeIP = clientIP;

    // 1 minute session
    sessionTimeout = millis() + 60000;
    logintime = millis();
    // Set cookie
    config_server.sendHeader("Set-Cookie",
                             "session=" + activeSession + "; HttpOnly; Path=/");

    // Redirect to /security
    // config_server.sendHeader("Location", "/security");

    StaticJsonBuffer<256> responseBuffer;
    JsonObject &response = responseBuffer.createObject();

    response["Flag"] = true;
    response["Message"] = "success";

    // JsonObject &data = response.createNestedObject("Data");
    // data["token"] = tokenToString();
    // data["valid_for"] = TOKEN_VALID_SECONDS;

    String output;
    response.printTo(output);
    config_server.send(200, "application/json", output);

    // config_server.send(303);

    // return;
  } else if ((user == "operator_001") && (pass == "admin@123"))
  // if ((user == "secadmin_001") && (passw == "123"))
  //  if ((user == "bansee") && (passw == "123"))
  {
    isLoggedIn = true;
    setFloatValue(SECURITY_CHECK, 4);
    activeSession = generateSession();
    storeIP = clientIP;

    // 1 minute session
    sessionTimeout = millis() + 60000;
    logintime = millis();
    // Set cookie
    config_server.sendHeader("Set-Cookie",
                             "session=" + activeSession + "; HttpOnly; Path=/");

    // Redirect to /security
    // config_server.sendHeader("Location", "/security");

    StaticJsonBuffer<256> responseBuffer;
    JsonObject &response = responseBuffer.createObject();

    response["Flag"] = true;
    response["Message"] = "success";

    // JsonObject &data = response.createNestedObject("Data");
    // data["token"] = tokenToString();
    // data["valid_for"] = TOKEN_VALID_SECONDS;

    String output;
    response.printTo(output);
    config_server.send(200, "application/json", output);

    // config_server.send(303);

    // return;
  } else if ((user == "viewer_001") && (pass == "admin@123"))
  // if ((user == "secadmin_001") && (passw == "123"))
  //  if ((user == "bansee") && (passw == "123"))
  {
    isLoggedIn = true;
    setFloatValue(SECURITY_CHECK, 5);
    activeSession = generateSession();
    storeIP = clientIP;

    // 1 minute session
    sessionTimeout = millis() + 60000;
    logintime = millis();
    // Set cookie
    config_server.sendHeader("Set-Cookie",
                             "session=" + activeSession + "; HttpOnly; Path=/");

    // Redirect to /security
    // config_server.sendHeader("Location", "/security");

    StaticJsonBuffer<256> responseBuffer;
    JsonObject &response = responseBuffer.createObject();

    response["Flag"] = true;
    response["Message"] = "success";

    // JsonObject &data = response.createNestedObject("Data");
    // data["token"] = tokenToString();
    // data["valid_for"] = TOKEN_VALID_SECONDS;

    String output;
    response.printTo(output);
    config_server.send(200, "application/json", output);

    // config_server.send(303);

    // return;
  } else {
    isLoggedIn = false;
    config_server.send(401, "application/json",
                       "{\"Flag\":false,\"Message\":\"Username or password "
                       "incorrect\",\"Data\":null}");
  }
}

// ---------------- API HANDLERS ----------------
void sendUnauthorized() {
  config_server.send(
      401, "application/json",
      "{\"Flag\":false,\"Message\":\"UNAUTHORIZED\",\"Data\":null}");
}
void sendTokenExpired() {
  config_server.send(
      401, "application/json",
      "{\"Flag\":false,\"Message\":\"TOKEN_EXPIRED\",\"Data\":null}");
}
void sendnotloggedin() {
  config_server.send(401, "application/json",
                     "{\"Flag\":false,\"Message\":\"fail\",\"Data\":null}");
}
void handleWriteCertificate() {
  if (getFloatValue(SECURITY_CHECK) == 2) {
    setFloatValue(LAST_QUERY, rtcSeconds);
    uint8_t cert_type = 0;
    if (!authenticateRequest())
      return;

    String certPath = getCertPathFromQueryRaw();
    // debug_info3("CERT PATH = " + certPath);

    if (certPath == "") {
      config_server.send(
          400, "application/json",
          "{\"Flag\":false,\"Message\":\"INVALID_FILENAME\",\"Data\":null}");
      return;
    }

    if (certPath == "/key.pem")

    {
      cert_type = 1;
    }

    if (certPath == "/rootCA.pem") {
      cert_type = 2;
    }
    if (certPath == "/client.pem") {
      cert_type = 3;
    }

    if (certPath == "/key1.pem")

    {
      cert_type = 4;
    }

    if (certPath == "/rootCA1.pem") {
      cert_type = 5;
    }
    if (certPath == "/client1.pem") {
      cert_type = 6;
    }

    if ((certPath == "/rootCA.pem") || (certPath == "/client.pem") ||
        (certPath == "/key.pem") || (certPath == "/rootCA1.pem") ||
        (certPath == "/client1.pem") || (certPath == "/key1.pem")) {
      Spiffs.remove(certPath);
      debug_info3("Removed file: " + certPath);
    }

    if ((certPath == "/uuid.csv") || (certPath == "/req.csv") ||
        (certPath == "/dev.csv") || (certPath == "/net.csv") ||
        (certPath == "/rootCA.pem") || (certPath == "/client.pem") ||
        (certPath == "/key.pem") || (certPath == "/rootCA1.pem") ||
        (certPath == "/client1.pem") || (certPath == "/key1.pem") ||
        (certPath == "/importconfig.csv")) {
      if (!mount("config")) {
        unmount();
        delay(100);
        mount("config");
      }
    } else {
      if (getFloatValue(WINDBOND_DETECTED) == 1) {
        if (!mount("storage")) {
          unmount();
          delay(100);
          mount("storage");
        }
      } else {
        if (!mount("core")) {
          unmount();
          delay(100);
          mount("core");
        }
      }
    }

    String pemData = config_server.arg("plain");

    // debug_info3("PEM LENGTH = " + String(pemData.length()));

    if (pemData.length() < 1000) {
      if (cert_type == 1)

      {
        setFloatValue(CERT_1_AVAILABLE, 0);
      }

      if (cert_type == 2)

      {
        setFloatValue(CERT_2_AVAILABLE, 0);
      }
      if (cert_type == 3)

      {
        setFloatValue(CERT_3_AVAILABLE, 0);
      }

      config_server.send(400, "application/json",
                         "{\"Flag\":false,\"Message\":\"File not uploaded "
                         "properly\",\"Data\":null}");
      return;
    }

    File f = Spiffs.open(certPath, "w");

    if (!f) {
      if (cert_type == 1)

      {
        setFloatValue(CERT_1_AVAILABLE, 0);
      }

      if (cert_type == 2)

      {
        setFloatValue(CERT_2_AVAILABLE, 0);
      }
      if (cert_type == 3)

      {
        setFloatValue(CERT_3_AVAILABLE, 0);
      }

      if (cert_type == 4)

      {
        setFloatValue(CERT1_1_AVAILABLE, 0);
      }

      if (cert_type == 5)

      {
        setFloatValue(CERT1_2_AVAILABLE, 0);
      }
      if (cert_type == 6)

      {
        setFloatValue(CERT1_3_AVAILABLE, 0);
      }

      config_server.send(500, "application/json",
                         "{\"Flag\":false,\"Message\":\"Unable to write "
                         "certificate\",\"Data\":null}");
      return;
    }

    size_t writtenBytes = f.print(pemData);
    f.close();

    // debug_info3("Written Bytes: " + String(writtenBytes));

    if (writtenBytes != pemData.length()) {
      if (cert_type == 1)

      {
        setFloatValue(CERT_1_AVAILABLE, 0);
      }

      if (cert_type == 2)

      {
        setFloatValue(CERT_2_AVAILABLE, 0);
      }
      if (cert_type == 3)

      {
        setFloatValue(CERT_3_AVAILABLE, 0);
      }
      if (cert_type == 4)

      {
        setFloatValue(CERT1_1_AVAILABLE, 0);
      }

      if (cert_type == 5)

      {
        setFloatValue(CERT1_2_AVAILABLE, 0);
      }
      if (cert_type == 6)

      {
        setFloatValue(CERT1_3_AVAILABLE, 0);
      }
      config_server.send(500, "application/json",
                         "{\"Flag\":false,\"Message\":\"Certificate write "
                         "failed\",\"Data\":null}");
      return;
    }

    if (!Spiffs.exists(certPath)) {
      if (cert_type == 1)

      {
        setFloatValue(CERT_1_AVAILABLE, 0);
      }

      if (cert_type == 2)

      {
        setFloatValue(CERT_2_AVAILABLE, 0);
      }
      if (cert_type == 3)

      {
        setFloatValue(CERT_3_AVAILABLE, 0);
      }

      if (cert_type == 4)

      {
        setFloatValue(CERT1_1_AVAILABLE, 0);
      }

      if (cert_type == 5)

      {
        setFloatValue(CERT1_2_AVAILABLE, 0);
      }
      if (cert_type == 6)

      {
        setFloatValue(CERT1_3_AVAILABLE, 0);
      }

      config_server.send(
          500, "application/json",
          "{\"Flag\":false,\"Message\":\"File not stored\",\"Data\":null}");
      return;
    }

    File verifyFile = Spiffs.open(certPath, "r");

    if (!verifyFile) {
      if (cert_type == 1)

      {
        setFloatValue(CERT_1_AVAILABLE, 0);
      }

      if (cert_type == 2)

      {
        setFloatValue(CERT_2_AVAILABLE, 0);
      }
      if (cert_type == 3)

      {
        setFloatValue(CERT_3_AVAILABLE, 0);
      }
      if (cert_type == 4)

      {
        setFloatValue(CERT1_1_AVAILABLE, 0);
      }

      if (cert_type == 5)

      {
        setFloatValue(CERT1_2_AVAILABLE, 0);
      }
      if (cert_type == 6)

      {
        setFloatValue(CERT1_3_AVAILABLE, 0);
      }

      config_server.send(
          500, "application/json",
          "{\"Flag\":false,\"Message\":\"Verification failed\",\"Data\":null}");
      return;
    }

    size_t storedSize = verifyFile.size();
    verifyFile.close();

    // debug_info3("Stored Size: " + String(storedSize));

    if (storedSize != pemData.length()) {
      if (cert_type == 1)

      {
        setFloatValue(CERT_1_AVAILABLE, 0);
      }

      if (cert_type == 2)

      {
        setFloatValue(CERT_2_AVAILABLE, 0);
      }
      if (cert_type == 3)

      {
        setFloatValue(CERT_3_AVAILABLE, 0);
      }
      if (cert_type == 4)

      {
        setFloatValue(CERT1_1_AVAILABLE, 0);
      }

      if (cert_type == 5)

      {
        setFloatValue(CERT1_2_AVAILABLE, 0);
      }
      if (cert_type == 6)

      {
        setFloatValue(CERT1_3_AVAILABLE, 0);
      }
      config_server.send(
          500, "application/json",
          "{\"Flag\":false,\"Message\":\"File corrupted\",\"Data\":null}");
      return;
    }

    if (cert_type == 1)

    {
      setFloatValue(SSL_CK, 1);
      setFloatValue(CERT_1_AVAILABLE, 1);
    }

    if (cert_type == 2)

    {
      setFloatValue(SSL_CA, 1);
      setFloatValue(CERT_2_AVAILABLE, 1);
    }
    if (cert_type == 3)

    {
      setFloatValue(SSL_CC, 1);
      setFloatValue(CERT_3_AVAILABLE, 1);
    }

    if (cert_type == 4)

    {
      setFloatValue(SSL_CK_1, 1);
      setFloatValue(CERT1_1_AVAILABLE, 1);
    }

    if (cert_type == 5)

    {
      setFloatValue(SSL_CA_1, 1);
      setFloatValue(CERT1_2_AVAILABLE, 1);
    }
    if (cert_type == 6)

    {
      setFloatValue(SSL_CC_1, 1);
      setFloatValue(CERT1_3_AVAILABLE, 1);
    }

    // debug_info3("Certificate stored successfully");
    savedatatoflash();
    config_server.send(200, "application/json",
                       "{\"Flag\":true,\"Message\":\"success\",\"Data\":null}");
  } else {
    sendUnauthorized();
  }
}

void handleBrokerStatus() {
  setFloatValue(LAST_QUERY, rtcSeconds);
  if (!authenticateRequest())
    return;

  int status = (int)getFloatValue(GPRS_STATUS);

  String json = "{"
                "\"Flag\": true,"
                "\"Message\": \"success\","
                "\"Data\": {"
                "\"status\": " +
                String(status) +
                ","
                "\"statusText\": \"" +
                getStatusText(status) +
                "\""
                "}"
                "}";

  config_server.send(200, "application/json", json);
}
String getStatusText(int status) {
  switch (status) {
  case NOT_STARTED:
    return "NOT_STARTED";
  case ROOTCA_CERTIFICATE_LOADING:
    return "ROOTCA_CERTIFICATE_LOADING";
  case CLIENT_CERTIFICATE_LOADING:
    return "CLIENT_CERTIFICATE_LOADING";
  case KEY_CERTIFICATE_LOADING:
    return "KEY_CERTIFICATE_LOADING";
  case BROKER_CREDENTIALS_LOADED:
    return "BROKER_CREDENTIALS_LOADED";
  case ESTABLISHING_SECURE_CONNECTION:
    return "ESTABLISHING_SECURE_CONNECTION";
  case CONNECTED:
    return "CONNECTED";
  case ERROR_STATE:
    return "ERROR";
  default:
    return "UNKNOWN";
  }
}
void handleStartConnectionProcess() {

  if (getFloatValue(SECURITY_CHECK) == 2) {

    setFloatValue(LAST_QUERY, rtcSeconds);
    // Token must exist and must be valid
    if (!authenticateRequest())
      return;

    if ((getFloatValue(CERT_1_AVAILABLE) == 0) ||
        (getFloatValue(CERT_2_AVAILABLE) == 0) ||
        (getFloatValue(CERT_3_AVAILABLE) == 0) ||
        (getFloatValue(BROKER_CFG_OK) == 0)) {
      String failJson =
          "{"
          "\"Flag\": false,"
          "\"Message\": \"FAIL\","
          "\"Data\": {"
          "\"status\": -1,"
          "\"statusText\": \"ERROR\","
          "\"error\": \"Missing certificates or broker configuration\""
          "}"
          "}";

      config_server.send(400, "application/json", failJson);
      return;
    }
    // setFloatValue(GPRS_EN, 1);
    setFloatValue(GPRS_STATUS, ROOTCA_CERTIFICATE_LOADING);
    delay(10);
    setFloatValue(MODSTATUS, 0);
    // setFloatValue(CERT, 1);
    String successJson = "{"
                         "\"Flag\": true,"
                         "\"Message\": \"success\","
                         "\"Data\": {"
                         "\"status\": 1,"
                         "\"statusText\": \"ROOTCA_CERTIFICATE_LOADING\""
                         "}"
                         "}";

    config_server.send(200, "application/json", successJson);
    setFloatValue(MODSTATUS, 0);
    setFloatValue(GPRS_START, 1);
    debug_info3("Gprs Connectivity process start....");
    debug_info3("MODSTATUS:" + String(getFloatValue(MODSTATUS)));
    debug_info3("GPRS_START:" + String(getFloatValue(GPRS_START)));
    delay(10);
    setFloatValue(SSL_GSM, 2);
    setFloatValue(CERT_CNT, 1);
    setFloatValue(MODSTATUS, 0);
    delay(100);
    setFloatValue(MODSTATUS, 0);
    setFloatValue(MQTT_STAGE, 0);
    setFloatValue(DEV_REG_ACT, 0);
    setFloatValue(CONNECTION, 0);
    delay(10);
    // debug_info3("MODSTATUS1111:" + String(getFloatValue(MODSTATUS)));
  } else {
    sendUnauthorized();
  }
}
String getCertPathFromQuery1() {
  if (!config_server.hasArg("filename")) {
    // Serial.println("ERROR: filename arg missing");
    return "";
  }

  String filename = config_server.arg("filename");
  filename.trim();

  if (filename == "rootCA")
    return "/rootCA.pem";
  if (filename == "client")
    return "/client.pem";
  if (filename == "key")
    return "/key.pem";

  return "";
}
String getCertPathFromQueryRaw() {
  if (config_server.args() == 0) {
    // Serial.println("ERROR: No query arg");
    return "";
  }

  String query = config_server.arg(0);
  query.trim();

  // Serial.println("RAW QUERY = " + query);

  if (query == "rootCA.pem")
    return "/rootCA.pem";
  if (query == "client.pem")
    return "/client.pem";
  if (query == "key.pem")
    return "/key.pem";

  return "";
}

void handleMqttServer() {
  if (getFloatValue(SECURITY_CHECK) == 2) {
    setFloatValue(LAST_QUERY, rtcSeconds);
    // Token must exist and must be valid
    if (!authenticateRequest())
      return;
    if (config_server.method() == HTTP_POST) {
      String body = config_server.arg("plain");
      StaticJsonBuffer<1024> jsonBuffer;
      JsonObject &root = jsonBuffer.parseObject(body);

      if (!root.success()) {
        // setFloatValue(BROKER_CFG_OK,0);
        //  debug_info3("JSON parse failed!");
        config_server.send(
            400, "application/json",
            "{\"Flag\":false,\"Message\":\"INVALID_JSON\",\"Data\":null}");
        return;
      }
      if (!root.containsKey("http_url") || !root.containsKey("http_port") ||
          !root.containsKey("imei") || !root.containsKey("username") ||
          !root.containsKey("password")) {
        // setFloatValue(BROKER_CFG_OK,0);
        config_server.send(400, "application/json",
                           "{\"Flag\":false,\"Message\":\"Required field not "
                           "provided\",\"Data\":null}");
        return;
      }
      user1 = root["http_url"] | "";
      http_port = root["http_port"] | 0;
      username = root["username"] | "";
      password = root["password"] | "";
      devimei = root["imei"] | "";

      if (user1.length() == 0 || devimei.length() == 0 ||
          username.length() == 0 || password.length() == 0) {
        config_server.send(422, "application/json",
                           "{\"Flag\":false,\"Message\":\"Invalid format or "
                           "value\",\"Data\":null}");

        return;
      }
      if (http_port <= 0 || http_port > 65535) {
        config_server.send(422, "application/json",
                           "{\"Flag\":false,\"Message\":\"Invalid port "
                           "value\",\"Data\":null}");

        return;
      }

      cfg.text_store(34, user1);
      cfg.text_store(35, username);
      cfg.text_store(36, password);

      savedatatoflash();
      config_server.send(
          200, "application/json",
          "{\"Flag\":true,\"Message\":\"success\",\"Data\":null}");
      return;
    }

    if (config_server.method() == HTTP_GET) {

      String json = "{";
      json += "\"Flag\":true,";
      json += "\"Message\":\"success\",";
      json += "\"Data\":{";
      json += "\"http_url\":\"" + user1 + "\",";
      json += "\"http_port\":" + String(http_port) + ",";
      json += "\"imei\":\"" + devimei + "\",";
      json += "\"username\":\"" + username + "\",";
      json += "\"password\":\"" + password + "\",";

      json += "}}";

      config_server.send(200, "application/json", json);
      return;
    }

    config_server.send(
        405, "application/json",
        "{\"Flag\":false,\"Message\":\"METHOD_NOT_ALLOWED\",\"Data\":null}");
  } else {
    sendUnauthorized();
  }
}
void handleRemoteServer() {
  if (getFloatValue(SECURITY_CHECK) == 2) {

    setFloatValue(LAST_QUERY, rtcSeconds);
    // Token must exist and must be valid
    if (!authenticateRequest())
      return;
    if (config_server.method() == HTTP_POST) {
      String body = config_server.arg("plain");
      StaticJsonBuffer<1024> jsonBuffer;
      JsonObject &root = jsonBuffer.parseObject(body);

      if (!root.success()) {
        // setFloatValue(BROKER_CFG_OK,0);
        //  debug_info3("JSON parse failed!");
        config_server.send(
            400, "application/json",
            "{\"Flag\":false,\"Message\":\"INVALID_JSON\",\"Data\":null}");
        return;
      }
      if (!root.containsKey("server_url") || !root.containsKey("server_port") ||
          !root.containsKey("client_id") || !root.containsKey("username") ||
          !root.containsKey("password") || !root.containsKey("solution_type")) {
        // setFloatValue(BROKER_CFG_OK,0);
        config_server.send(400, "application/json",
                           "{\"Flag\":false,\"Message\":\"Required field not "
                           "provided\",\"Data\":null}");
        return;
      }
      // if (root.success())
      // {
      //   root.printTo(Serial); // Compact JSON
      //   Serial.println();

      //   // Pretty formatted JSON
      //   root.prettyPrintTo(Serial);
      //   Serial.println();
      // }
      // else
      // {
      //   Serial.println("JSON Parse Failed");
      // }
      server_url = root["server_url"] | "";
      int server_port = root["server_port"] | 0;
      setFloatValue(PORT, server_port);
      client_id = root["client_id"] | "";
      username = root["username"] | "";
      password = root["password"] | "";
      solution_type = root["solution_type"] | "";
      if (root.containsKey("imei")) {
        devimei = root["imei"] | "";
      }
      if (solution_type == "standalonesolarpump") {
        setFloatValue(IOT_SOLUTION, 0);
      } else if (solution_type == "gridconnectedsolarpump") {
        setFloatValue(IOT_SOLUTION, 1);
      } else if (solution_type == "solarmw") {
        setFloatValue(IOT_SOLUTION, 2);
      } else if (solution_type == "ongridrooftop") {
        setFloatValue(IOT_SOLUTION, 3);
      } else if (solution_type == "offgridrooftop") {
        setFloatValue(IOT_SOLUTION, 4);
      } else if (solution_type == "rms") {
        setFloatValue(IOT_SOLUTION, 5);
      } else if (solution_type == "utilityscalesolar") {
        setFloatValue(IOT_SOLUTION, 6);
      } else if (solution_type == "rooftopsolar") {
        setFloatValue(IOT_SOLUTION, 7);
      } else if (solution_type == "substation") {
        setFloatValue(IOT_SOLUTION, 8);
      } else {
        setFloatValue(IOT_SOLUTION, 3);
      }

      url1 = root["server_url1"] | "";
      int server_port1 = root["server_port1"] | 0;
      setFloatValue(PORT1, server_port1);
      clientStr1 = root["client_id1"] | "";
      mqttuser1 = root["username1"] | "";
      mqttpass1 = root["password1"] | "";
      solution_type_c1 = root["solution_type1"] | "";
      if (root.containsKey("imei1")) {
        devimei1 = root["imei1"] | "";
      }
      // devimei1 = root["imei1"] | "";
      if (solution_type_c1 == "standalonesolarpump") {
        setFloatValue(IOT_SOLUTION_C1, 0);
      } else if (solution_type_c1 == "gridconnectedsolarpump") {
        setFloatValue(IOT_SOLUTION_C1, 1);
      } else if (solution_type_c1 == "solarmw") {
        setFloatValue(IOT_SOLUTION_C1, 2);
      } else if (solution_type_c1 == "ongridrooftop") {
        setFloatValue(IOT_SOLUTION_C1, 3);
      } else if (solution_type_c1 == "offgridrooftop") {
        setFloatValue(IOT_SOLUTION_C1, 4);
      } else if (solution_type_c1 == "rms") {
        setFloatValue(IOT_SOLUTION_C1, 5);
      } else if (solution_type_c1 == "utilityscalesolar") {
        setFloatValue(IOT_SOLUTION_C1, 6);
      } else if (solution_type_c1 == "rooftopsolar") {
        setFloatValue(IOT_SOLUTION_C1, 7);
      } else if (solution_type_c1 == "substation") {
        setFloatValue(IOT_SOLUTION_C1, 8);
      } else {
        setFloatValue(IOT_SOLUTION_C1, 3);
      }

      if (server_url.length() == 0 || client_id.length() == 0 ||
          username.length() == 0 || password.length() == 0) {
        config_server.send(422, "application/json",
                           "{\"Flag\":false,\"Message\":\"Invalid format or "
                           "value\",\"Data\":null}");

        return;
      }
      if (server_port <= 0 || server_port > 65535) {
        config_server.send(422, "application/json",
                           "{\"Flag\":false,\"Message\":\"Invalid port "
                           "value\",\"Data\":null}");

        return;
      }
      //      if (solution_type != "standalonesolarpump" || solution_type !=
      //      "gridconnectedsolarpump" || solution_type != "solarmw" ||
      //      solution_type != "ongridrooftop" || solution_type !=
      //      "offgridrooftop" || solution_type != "rms" || solution_type !=
      //      "utilityscalesolar" || solution_type != "rooftopsolar" ||
      //      solution_type != "substation")
      //      {
      //        config_server.send(422, "application/json",
      //                           "{\"Flag\":false,\"Message\":\"Invalid
      //                           solution_type value\",\"Data\":null}");
      //        return;
      //      }

      url = server_url;
      clientStr = client_id;
      mqttuser = username;
      mqttpass = password;

      // cfg.text_store(6, server_url);
      // cfg.text_store(7, client_id);
      // cfg.text_store(8, username);
      // cfg.text_store(9, password);

      cfg.text_store(2, url1);
      cfg.text_store(32, clientStr1);
      cfg.text_store(4, mqttuser1);
      cfg.text_store(5, mqttpass1);
      cfg.text_store(26, devimei);
      cfg.text_store(31, devimei1);
      setFloatValue(BROKER_CFG_OK, 1);

      saveRegister(IOT_SOLUTION, 0);
      saveRegister(IOT_SOLUTION_C1, 0);
      savedatatoflash();

      if (!cfg.text_store(6, server_url) || !cfg.text_store(7, client_id) ||
          !cfg.text_store(8, username) || !cfg.text_store(9, password)) {
        config_server.send(500, "application/json",
                           "{\"Flag\":false,\"Message\":\"Configuration save "
                           "failure\",\"Data\":null}");
        return;
      }
      config_server.send(
          200, "application/json",
          "{\"Flag\":true,\"Message\":\"success\",\"Data\":null}");
      return;
    }

    if (config_server.method() == HTTP_GET) {

      url = server_url;
      clientStr = client_id;
      mqttuser = username;
      mqttpass = password;

      url = cfg.text_read(6);
      clientStr = cfg.text_read(7);
      mqttuser = cfg.text_read(8);
      mqttpass = cfg.text_read(9);

      url1 = cfg.text_read(2);
      clientStr1 = cfg.text_read(32);
      mqttuser1 = cfg.text_read(4);
      mqttpass1 = cfg.text_read(5);
      solution_type = String(getFloatValue(IOT_SOLUTION));

      devimei = cfg.text_read(26);
      devimei1 = cfg.text_read(31);

      switch (getIntValue(IOT_SOLUTION)) {
      case 0:
        solution_type = "standalonesolarpump";
        break;
      case 1:
        solution_type = "gridconnectedsolarpump";
        break;
      case 2:
        solution_type = "solarmw";
        break;
      case 3:
        solution_type = "ongridrooftop";
        break;
      case 4:
        solution_type = "offgridrooftop";
        break;
      case 5:
        solution_type = "rms";
        break;
      case 6:
        solution_type = "utilityscalesolar";
        break;
      case 7:
        solution_type = "rooftopsolar";
        break;
      case 8:
        solution_type = "substation";
        break;

      default:
        solution_type = "rms";
      }
      solution_type_c1 = String(getFloatValue(IOT_SOLUTION_C1));
      switch (getIntValue(IOT_SOLUTION_C1)) {
      case 0:
        solution_type_c1 = "standalonesolarpump";
        break;
      case 1:
        solution_type_c1 = "gridconnectedsolarpump";
        break;
      case 2:
        solution_type_c1 = "solarmw";
        break;
      case 3:
        solution_type_c1 = "ongridrooftop";
        break;
      case 4:
        solution_type_c1 = "offgridrooftop";
        break;
      case 5:
        solution_type_c1 = "rms";
        break;
      case 6:
        solution_type_c1 = "utilityscalesolar";
        break;
      case 7:
        solution_type_c1 = "rooftopsolar";
        break;
      case 8:
        solution_type_c1 = "substation";
        break;

      default:
        solution_type_c1 = "rms";
      }

      String json = "{";
      json += "\"Flag\":true,";
      json += "\"Message\":\"success\",";
      json += "\"Data\":{";
      json += "\"server_url\":\"" + url + "\",";
      json += "\"server_port\":" + String(getFloatValue(PORT)) + ",";
      json += "\"client_id\":\"" + clientStr + "\",";
      json += "\"username\":\"" + mqttuser + "\",";
      json += "\"password\":\"" + mqttpass + "\",";
      json += "\"solution_type\":\"" + solution_type + "\",";
      json += "\"imei\":\"" + devimei + "\",";

      json += "\"server_url1\":\"" + url1 + "\",";
      json += "\"server_port1\":" + String(getFloatValue(PORT1)) + ",";
      json += "\"client_id1\":\"" + clientStr1 + "\",";
      json += "\"username1\":\"" + mqttuser1 + "\",";
      json += "\"password1\":\"" + mqttpass1 + "\",";
      json += "\"solution_type1\":\"" + solution_type_c1 + "\",";
      json += "\"devimei1\":\"" + devimei1 + "\"";
      json += "}}";

      config_server.send(200, "application/json", json);
      return;
    }

    config_server.send(
        405, "application/json",
        "{\"Flag\":false,\"Message\":\"METHOD_NOT_ALLOWED\",\"Data\":null}");
  } else {
    sendUnauthorized();
  }
}

bool isAuthenticated() {
  if (!config_server.hasHeader("Cookie")) {
    return false;
  }

  String cookie = config_server.header("Cookie");

  if (cookie.indexOf("session=" + activeSession) >= 0 &&
      millis() < sessionTimeout) {
    sessionTimeout = millis() + 60000;
    return true;
  }
  isLoggedIn = false;
  activeSession = "";
  return false;
}

void handleValidateToken() {
  setFloatValue(LAST_QUERY, rtcSeconds);
  IPAddress clientIP = config_server.client().remoteIP();
  if (isLoggedIn && storeIP == clientIP) {
    if (getFloatValue(SECURITY_CHECK) == 1) {
      if (!config_server.hasHeader("Authorization")) {
        config_server.send(
            401, "application/json",
            "{\"Flag\":false,\"Message\":\"UNAUTHORIZED\",\"Data\":null}");
        return;
      }

      String auth = config_server.header("Authorization");

      if (!auth.startsWith("Bearer ")) {
        config_server.send(
            401, "application/json",
            "{\"Flag\":false,\"Message\":\"UNAUTHORIZED\",\"Data\":null}");
        return;
      }

      if (tokenExpiresIn() == 0) {
        config_server.send(
            401, "application/json",
            "{\"Flag\":false,\"Message\":\"TOKEN_EXPIRED\",\"Data\":null}");
        return;
      }

      if (auth.substring(7) != tokenToString()) {
        config_server.send(
            401, "application/json",
            "{\"Flag\":false,\"Message\":\"UNAUTHORIZED\",\"Data\":null}");
        return;
      }

      String json = "{"
                    "\"Flag\":true,"
                    "\"Message\":\"success\","
                    "\"Data\":{"
                    "\"authenticated\":true,"
                    "\"token_status\":\"VALID\","
                    "\"expires_in\":" +
                    String(tokenExpiresIn()) +
                    "}"
                    "}";
      config_server.send(200, "application/json", json);
    }

    if ((getFloatValue(SECURITY_CHECK) == 2) ||
        (getFloatValue(SECURITY_CHECK) == 3) ||
        (getFloatValue(SECURITY_CHECK) == 4) ||
        (getFloatValue(SECURITY_CHECK) == 5)) {
      if (!isAuthenticated()) {
        // Serial.println("is not authenticated....");
        config_server.send(
            401, "application/json",
            "{\"Flag\":false,\"Message\":\"UNAUTHORIZED\",\"Data\":null}");
        isLoggedIn = false;
        setFloatValue(SECURITY_CHECK, 0);
      } else {
        if (isLoggedIn && storeIP == clientIP) {
          StaticJsonBuffer<256> responseBuffer;
          JsonObject &response = responseBuffer.createObject();

          response["Flag"] = true;
          response["Message"] = "success";

          // JsonObject &data = response.createNestedObject("Data");
          // data["token"] = tokenToString();
          // data["valid_for"] = TOKEN_VALID_SECONDS;

          String output;
          response.printTo(output);
          config_server.send(200, "application/json", output);
          //   config_server.send(200, "text/html", htmlContentfile);
        } else {
          isLoggedIn = false;
          config_server.send(
              401, "application/json",
              "{\"Flag\":false,\"Message\":\"UNAUTHORIZED\",\"Data\":null}");
          setFloatValue(SECURITY_CHECK, 0);
          // config_server.send(200, "text/html", loginpage1);
        }
      }
      //   String json =
      //       "{"
      //       "\"Flag\":true,"
      //       "\"Message\":\"success\","
      //       "\"Data\":{"
      //       "\"authenticated\":true,"
      //       "\"token_status\":\"VALID\","
      //       "\"expires_in\":" +
      //       String(tokenExpiresIn()) + "}"
      //                                  "}";
      // }
      //      config_server.send(200, "application/json", json);
    } else {
      isLoggedIn = false;
      config_server.send(
          401, "application/json",
          "{\"Flag\":false,\"Message\":\"Login again..\",\"Data\":null}");
      return;
    }
  }
}
const char *loginpage1 = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Web Config Page</title>
<style>
body{
  margin:0;
  font-family:Arial;
  height:100vh;
  display:flex;
  justify-content:center;
  align-items:center;
  background:linear-gradient(135deg,#1e3c72,#2a5298);
}

.box{
  width:320px;
  padding:25px;
  border-radius:12px;
  background:#ffffffee;
  box-shadow:0 4px 10px rgba(0,0,0,.2);
}

h2{
  text-align:center;
  margin:0 0 20px;
  color:#1e3c72;
}

input{
  width:100%;
  height:42px;
  margin-bottom:15px;
  border:1px solid #ccc;
  border-radius:6px;
  padding:0 10px;
  box-sizing:border-box;
  font-size:15px;
}

input:focus{
  outline:none;
  border-color:#2a5298;
}

button{
  width:100%;
  height:42px;
  border:none;
  border-radius:6px;
  background:#2a5298;
  color:#fff;
  font-size:15px;
  cursor:pointer;
}

button:hover{
  background:#1e3c72;
}

#errorMsg{
  color:red;
  text-align:center;
  font-size:13px;
  min-height:18px;
}
</style>
</head>

<body>

<div class="box">

<h2>Device Login</h2>

<div id="errorMsg"></div>

<form id="loginForm">

<input type="text" id="username" placeholder="Username" required>

<input type="password" id="password" placeholder="Password" required>

<button type="submit">Login</button>

</form>

</div>

<script>
document.getElementById("loginForm").onsubmit=function(e){

e.preventDefault();

fetch('/api/login1',{
method:'POST',
headers:{'Content-Type':'application/x-www-form-urlencoded'},
body:'username='+encodeURIComponent(username.value)+
'&password='+encodeURIComponent(password.value)
})

.then(r => r.json())

.then(d => {

console.log(d);

if(d.Flag){
sessionStorage.setItem("token",d.Data.token);

console.log(d.Data.token);
console.log("redirecting to sysinfo");
location="/SysInfo";

}else{

document.getElementById("errorMsg").innerHTML=d.Message;

}

})

.catch(()=>{

document.getElementById("errorMsg").innerHTML="Server Error";

});

};
</script>

</body>
</html>
)rawliteral";

String generateHtmlPage() {
  return R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RMS/Data Web Configuration</title>
<style>
body {font-family: Arial, sans-serif; background-color: #f4f4f9; margin: 20px; padding: 20px;} 
h2 { text-align: center; color: #333; } 
table { width: 100%;table-layout:fixed; border-collapse: collapse; margin: 20px 0; font-size: 16px; text-align: left; background-color: #ffffff;} 
th, td { border: 2px solid #dddddd; padding: 12px;font-size: 16px; } 
th { background-color: #516799; color: white; text-align: center; } 
td { background-color: #f9f9f9; text-align: center; } 
  /* Sidebar */
    .sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }.content {margin-left: 260px;padding: 20px;}
button {padding: 8px 16px;background-color: #516799;color: white;border: none;border-radius: 4px;cursor: pointer;}
button:hover { background-color: #3d5271;}
.storageInfo hr{margin:10px;}
</style>
</head>
<body>
  <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/api/login1";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
function confirmLogout(){
const logout = confirm("Are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/api/login1";});
}
else{
alert("you have not been logged out!");
return false;}
}          
</script>

<script>


function logout(){
  sessionStorage.clear();
  location.href="/";
}
</script>
<div class="content">
<h2>System Information</h2>
<table>
  <tr><th>Parameter</th><th>Value</th></tr>
  <tr><td>Make</td><td>Medha Techno Research</td></tr>
   <tr><td>Model Number</td><td>IOT Gateway 1000</td></tr>
     <tr><td>IMEI Number</td><td>)=====" +
         devimei + R"=====(</td></tr>
           <tr><td>MAC ID</td><td>)=====" +
         macAddress + R"=====(</td></tr>
  <tr><td>Firmware Version</td><td>)=====" +
         firmwareValue + R"=====(</td></tr>
         
</table>
</div>
</body>
</html>
)=====";
}

// const char *htmlPageModeSelection = R"=====(
const char *htmlserver = R"=====(
<!DOCTYPE html>
  <html>
  <head>
 <meta charset="UTF-8">
    <title>RMS HTTP Configuration</title>
    <style>
body { font-family: Arial, sans-serif; background-color: #f4f4f9; border: 2px solid #516799;margin: 0; border-radius: 8px; box-shadow: 0 4px 12px rgba(0, 0, 0, 0.2);}
.form-container {
      margin: 50px 280px;
      background-color: #fff;
      padding: 25px 30px;
      border-radius: 10px;
      box-shadow: 0 4px 12px rgba(0,0,0,0.1);
    }
h2 { text-align: center; color: #333; }
label { font-size: 16px; font-weight: bold;margin: 10px 0 5px;display: block; }
button {cursor: pointer;padding: 10px 20px; margin: 10px;font-size: 14px; background-color: #516799; color: white; border: none; border-radius: 5px; }
button:hover { background-color:  #0d47a1;}
input[type="submit"] {margin: 10px;}
input[type="text"], input[type="number"] { width: 80%; padding: 8px; margin-top: 5px; font-size: 13px;border: 1px solid #ccc; }
/* Sidebar */
    .sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }.content {margin-left: 260px;padding: 20px;}

.switch-container {display: flex;align-items: center;gap: 15px;margin-bottom: 30px;}
label {font-size: 18px;}
.switch {position: relative;display: inline-block;width: 60px;height: 34px;}
.switch input {opacity: 0;width: 0;height: 0;}
.slider {position: absolute; cursor: pointer;top: 0; left: 0;right: 0; bottom: 0;background-color: white;transition: 0.4s; border-radius: 34px;border: 1px solid #ccc;}
.slider:before {position: absolute;content: "";height: 26px; width: 26px;left: 4px; bottom: 4px;background-color: #ccc;transition: 0.4s;border-radius: 50%;}
input:checked + .slider {background-color: #82b9e0;}
input:checked + .slider:before {transform: translateX(26px);background-color: white;}
.storage Info hr{margin:10px;}
  h2 { text-align: center; color: #333; } 
      table { width: 100%; table-layout: fixed; border-collapse: collapse; margin: 20px 0; font-size: 16px; text-align: left; background-color: #ffffff;} 
      th, td { border: 2px solid #dddddd; padding: 12px; font-size: 16px; } 
      th { background-color: #516799; color: white; text-align: center; } 
      td { background-color: #f9f9f9; text-align: center; }
</style>
   <script>
    let intervalid =null;
       let retrycount = 0;
        const maxcount = 10;
     let i = 0;
        function nextStep() {
        
      fetch("/status_info_update", {
        method: "GET"
      
      })
      .then(response => response.json())
      .then(result => {
        
        console.log(result.status);
 for(let j= 1;j<6;j++){
            document.getElementById("s"+j).innerHTML = "Pending";
            document.getElementById("s"+j).className = "pending";
          }
           for(let i= 1;i<=result.status;i++){
            document.getElementById("s"+i).innerHTML = "Success";
            document.getElementById("s"+i).className = "Success";
          }
           
          
            
 if(result.status==6){
   clearInterval(intervalid);
intervalid =null;}

      
      })
      .catch(error => alert("Upload failed: " + error));
        retrycount++;
      if(retrycount > maxcount){

}
}

  function startProcess() {
  for(let j=1; j<7; j++){
    document.getElementById("s"+j).innerHTML = "Pending";
    document.getElementById("s"+j).className = "pending";
  }

  alert('Starting process...');
  fetch("/start_connection_process")
    .then(r => r.text())
    .then(msg => {
      console.log(msg);
      retrycount = 0;
      nextStep();
      if (intervalid === null) {
        intervalid = setInterval(nextStep, 1000);
      }
    })
    .catch(err => alert("Error starting process: " + err));
}
 </script>  
  </head>
  <body>
    <div class="sidebar">
   <a href="/SysInfo">System Information</a>
      
    
   
    
    
     <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
     <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>
    <script>
    document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/api/login1";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
    function togglePassword(span) {
  const passwordField = span.previousElementSibling;
  if (passwordField.type === "password") {
    passwordField.type = "text";
  } else {
    passwordField.type = "password";
  }
}
  function confirmLogout(){

const logout = confirm("are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/api/login1";});
}
else{
alert("you have not been logged out!");
return false;}
}

  </script>
    <div class="content">
      <h2>Remote Server Configuration</h2>
       <form method="POST" action="/submit-ssl">
        <label for="servername_ssl">HTTPs Server URL:</label>
        <input type="text" id="servername_ssl" name="servername_ssl" class="input-field" value="{SERVERNAME_SSL}">

        <label for="solution_type"><strong>Solution Type::</strong></label>
   <select id="solution_type" name="solution_type">
  <option value="1" {SOLUTION_TYPE_0}>standalonesolarpump</option>
  <option value="1" {SOLUTION_TYPE_1}>gridconnectedsolarpump</option>
  <option value="2" {SOLUTION_TYPE_2}>solarmw</option>
  <option value="3" {SOLUTION_TYPE_3}>ongridrooftop</option>
  <option value="4" {SOLUTION_TYPE_4}>offgridrooftop</option>
  <option value="5" {SOLUTION_TYPE_5}>rms</option>
  <option value="6" {SOLUTION_TYPE_6}>utilityscalesolar</option>
  <option value="7" {SOLUTION_TYPE_7}>rooftopsolar</option>
  <option value="8" {SOLUTION_TYPE_8}>substation</option>
</select>
       <label for="client_id">Client ID:</label>
        <input type="text" id="client_id" name="client_id" class="input-field" value="{CLIENT_ID}">
       <label for="server_port">Server Port:</label>
        <input type="text" id="server_port" name="server_port" class="input-field" value="{SERVER_PORT}">
  <label>HTTPs Server Username:</label>
  <input type="text" name="username" class="input-field" value="{USERNAME}">
  <label>HTTPs Server Password:</label>
  <div class="password-container" style="position: relative; width: 100%;">
    <input type="password" name="password" class="input-field" required value="{PASSWORD}"
      style="width: 82%; padding: 10px; padding-right: 35px; box-sizing: border-box; font-size: 16px;">
    <span class="toggle-password" onclick="togglePassword(this)"
      style="position: absolute; right: 20%; top: 40%; transform: translateY(-50%); cursor: pointer; font-size: 18px; color: #666;">👁️</span>
  </div>
   <button type="submit">Submit</button>

      </form>
      <button onclick="startProcess()">Initiate Connection Establishment Process</button>
      <table>
        <tr><th>Description</th><th>Status</th></tr>
        <tr><td style='text-align:left;'>HTTPs Server Connection Established</td><td id="s1" class="pending">{S1}</td></tr>
        <tr><td style='text-align:left;'>Device Manegement Server Info Downloaded</td><td id="s2" class="pending">{S2}</td></tr>
        <tr><td style='text-align:left;'>Device Manegement Server Connection Established</td><td id="s3" class="pending">{S3}</td></tr>
        <tr><td style='text-align:left;'>Info Topic Subscribed</td><td id="s4" class="pending">{S4}</td></tr>
        <tr><td style='text-align:left;'>RMS Data Published</td><td id="s5" class="pending">{S5}</td></tr>
        <tr><td style='text-align:left;'>Connection Establishment Process Completed</td><td id="s6" class="pending">{S6}</td></tr>
      </table>
    </div>
  </body>

</html>
)=====";

const char *simconfigure = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>RMS/Data Web Configuration</title>
  <style>
    body {
      margin: 0;
      font-family: Arial, sans-serif;
      background-color: #f4f4f9;
      color: #333;
    }
  h2 { text-align: center; color: #333; } 
    .sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }

    .storage-info {
      color: white;
      padding: 12px;
      font-size: 14px;
      line-height: 1.6;
    }
    .form-container {
      margin: 50px 280px;
      background-color: #fff;
      padding: 25px 30px;
      border-radius: 10px;
      box-shadow: 0 4px 12px rgba(0,0,0,0.1);
    }

    label {
      font-size: 15px;
      font-weight: bold;
      display: block;
      margin: 12px 0 6px;
    }

    input[type="text"],
    input[type="number"] {
      width: 85%;
      padding: 8px;
      font-size: 14px;
      border: 1px solid #ccc;
      border-radius: 4px;
    }

    input[readonly] {
      background-color: #f2f2f2;
    }

    button {
      cursor: pointer;
      padding: 10px 20px;
      margin-top: 15px;
      font-size: 14px;
      background-color: #516799;
      color: white;
      border: none;
      border-radius: 6px;
      transition: background 0.3s;
    }

    button:hover {
      background-color: #0d47a1;
    }

    .switch-container {
      display: flex;
      align-items: center;
      gap: 15px;
      margin: 20px 0;
    }

    .switch {
      position: relative;
      display: inline-block;
      width: 55px;
      height: 28px;
    }

    .switch input {
      opacity: 0;
      width: 0;
      height: 0;
    }

    .slider {
      position: absolute;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      cursor: pointer;
      background-color: #ddd;
      border-radius: 34px;
      transition: 0.4s;
    }

    .slider:before {
      position: absolute;
      content: "";
      height: 22px;
      width: 22px;
      left: 3px;
      bottom: 3px;
      background-color: white;
      border-radius: 50%;
      transition: 0.4s;
    }

    input:checked + .slider {
      background-color: #82b9e0;
    }

    input:checked + .slider:before {
      transform: translateX(26px);
    }
  </style>
</head>
<body>
  <div class="sidebar">
   <a href="/SysInfo">System Information</a>
      
    
   
    
    
     <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
     <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); 
        setTimeout(() => {
          window.location.href = "/api/login1";
        }, 5000); 
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
function confirmLogout(){
  const logout = confirm("Are you sure you want to log out?");
  if(logout){
    alert("you have been logged out!");
    return true;
  } else {
    alert("You have not been logged out!");
    return false;
  }
}
</script>
  <div class="form-container">
    <h2>Internet Serivce Configuration</h2>
    <form id="simForm" method="POST" action="/submit-sim">
      <label for="rssi_s">RSSI:</label>
      <input type="number" id="rssi_s" name="rssi_s" value="{RSSI}" readonly>
      <label for="current_sim"><strong>CURRENT SIM:</strong></label>
   <select id="current_sim" name="current_sim">
  <option value="1" {CURRENT_SIM_1}>1</option>
  <option value="1" {CURRENT_SIM_2}>2</option>
</select>
      
      <label for="apn">APN for SIM:</label>
      <input type="text" id="apn" name="apn" value="{APN}"><br>
      <button type="submit">Submit</button>
    </form>
  </div>

<script>
function loadData() {
  fetch('/api/config/isp')
    .then(res => res.json())
    .then(data => {
      apn.value  = data.Data.apn;
      sim.value  = data.Data.current_sim;
      rssi.value = data.Data.rssi_s;
    });
}

function save() {
  fetch('/api/config/isp', {
    method: 'POST',
    headers: {'Content-Type':'application/json'},
    body: JSON.stringify({ apn: apn.value })
  })
  .then(() => loadData());
}

window.onload = loadData;
</script>

</body>
</html>
)rawliteral";

void handlesim() {
  String page = simconfigure;
  page.replace("{SIM}",
               String(getFloatValue(SIM))); // String(getFloatValue(SIM)) sim
  // page.replace("{CURRENT_SIM}", simNum);
  page.replace("{CURRENT_SIM}", String(getFloatValue(SIM)));
  page.replace("{APN}", String(apn1)); // CONFIG_BRIDGE_MODEM_PPP_APN
  // page.replace("{APNN}", String(apn2)); // CONFIG_BRIDGE_MODEM_PPP_APN
  // page.replace("{DHCPIP}", "192.168.4.1"); page.replace("{SIMCOUNT}",
  // String(getFloatValue(SIM_SLOT_CHANGE_COUNT)));
  page.replace("{RSSI}", String(getFloatValue(RSSI_S)));
  config_server.send(200, "text/html", page);
  page = "";
}
void handleSubmitsim() {
  setFloatValue(SIM, config_server.arg("sim").toInt());
  // apn2 = config_server.arg("apnn").c_str();
  apn1 = config_server.arg("apn").c_str();
  // cfg.text_store(3, apn2);
  cfg.text_store(0, apn1);
  savedatatoflash();

  config_server.sendHeader("Location", "/IntSerConfig", true);
  config_server.send(303); // 303 See Other - Redirects back to the main page
}
void handleSimApi() { // Token must exist and must be valid
  setFloatValue(LAST_QUERY, rtcSeconds);
  if (!authenticateRequest())
    return;

  if (config_server.method() == HTTP_GET) {
    readdatafromflash();
    apn1 = cfg.text_read(0);
    apn2 = cfg.text_read(3);
    int current_sim = (int)getFloatValue(SIM);
    int rssi_s = (int)getFloatValue(RSSI_S);

    DynamicJsonBuffer jsonBuffer;
    JsonObject &root = jsonBuffer.createObject();

    root["Flag"] = true;
    root["Message"] = "success";

    JsonObject &data = root.createNestedObject("Data");

    data["apn"] = apn1;
    data["apn1"] = apn1;
    data["apn2"] = apn2;
    data["current_sim"] = current_sim;
    data["rssi_s"] = rssi_s;

    String response;
    root.printTo(response);

    config_server.send(200, "application/json", response);
    return;
  }

  if (config_server.method() == HTTP_POST) {
    String body = config_server.arg("plain");

    DynamicJsonBuffer jsonBuffer;
    JsonObject &root = jsonBuffer.parseObject(body);

    if (!root.success()) {
      config_server.send(
          400, "application/json",
          "{\"Flag\":false,\"Message\":\"Invalid JSON\",\"Data\":null}");
      return;
    }
    // if (root.success())
    // {
    //   root.printTo(Serial); // Compact JSON
    //   Serial.println();

    //   // Pretty formatted JSON
    //   root.prettyPrintTo(Serial);
    //   Serial.println();
    // }
    // else
    // {
    //   Serial.println("JSON Parse Failed");
    // }
    String apn1_val = "";
    // if (root.containsKey("apn1"))
    // {
    //   apn1_val = root["apn1"].as<String>();
    // }
    if (root.containsKey("apn")) {
      apn1_val = root["apn"].as<String>();
    }
    // String apn1_val = root["apn1"].as<String>();
    String apn2_val = "";
    if (root.containsKey("apn2")) {
      apn2_val = root["apn2"].as<String>();
    }
    int sim = root["current_sim"];

    if (apn1_val.length() == 0 || apn1_val.length() > 50) {
      config_server.send(
          422, "application/json",
          "{\"Flag\":false,\"Message\":\"Invalid APN1 value\",\"Data\":null}");
      return;
    }

    // if (apn2_val.length() == 0 || apn2_val.length() > 50)
    // {
    //   config_server.send(422, "application/json",
    //                      "{\"Flag\":false,\"Message\":\"Invalid APN2
    //                      value\",\"Data\":null}");
    //   return;
    // }

    if (sim != 1 && sim != 2) {
      config_server.send(
          422, "application/json",
          "{\"Flag\":false,\"Message\":\"Invalid SIM value\",\"Data\":null}");
      return;
    }

    setFloatValue(SIM, sim);

    cfg.text_store(0, apn1_val);
    cfg.text_store(3, apn2_val);
    savedatatoflash();
    config_server.send(200, "application/json",
                       "{\"Flag\":true,\"Message\":\"success\",\"Data\":null}");
    return;
  }

  config_server.send(
      405, "application/json",
      "{\"Flag\":false,\"Message\":\"METHOD_NOT_ALLOWED\",\"Data\":null}");
}

void handleISPPage() {
  if (getFloatValue(SECURITY_CHECK) == 2) {
    server.send(200, "text/html", simconfigure);
  } else {
    sendUnauthorized();
  }
}

// const char *htmlContent = R"rawliteral(
// <!DOCTYPE html>
// <html lang="en">
// <head>
//   <meta charset="UTF-8">
//  <title>RMS/Data Web Configuration</title>
//   <style>
//     /* General Page Styling */
//     body {
//       margin: 0;
//       font-family: Arial, sans-serif;
//       background-color: #f4f4f9;
//       color: #333;
//     }

//    h2 { text-align: center; color: #333; }

//     /* Sidebar */
//     .sidebar {
//       height: 100%;
//       width: 250px;
//       position: fixed;
//       top: 0;
//       left: 0;
//       background-color: #516799;
//       padding-top: 20px;
//       box-shadow: 2px 0 8px rgba(0,0,0,0.15);
//     }

//     .sidebar a {
//       padding: 12px 20px;
//       display: block;
//       color: #fff;
//       text-decoration: none;
//       font-size: 16px;
//       transition: background 0.3s;
//     }

//     .sidebar a:hover {
//       background-color: #82b9e0;
//     }

//     .sidebar hr {
//       margin: 15px 0;
//       border: 0.5px solid rgba(255,255,255,0.3);
//     }

//     .storage-info {
//       color: white;
//       padding: 12px;
//       font-size: 14px;
//       line-height: 1.6;
//     }

//     /* Form Container */
//     .form-container {
//       margin: 50px 280px;
//       background-color: #fff;
//       padding: 25px 30px;
//       border-radius: 10px;
//       box-shadow: 0 4px 12px rgba(0,0,0,0.1);
//     }

//     label {
//       font-size: 15px;
//       font-weight: bold;
//       display: block;
//       margin: 12px 0 6px;
//     }

//     input[type="text"],
//     input[type="number"] {
//       width: 85%;
//       padding: 8px;
//       font-size: 14px;
//       border: 1px solid #ccc;
//       border-radius: 4px;
//     }

//     button {
//       cursor: pointer;
//       padding: 10px 20px;
//       margin-top: 15px;
//       font-size: 14px;
//       background-color: #516799;
//       color: white;
//       border: none;
//       border-radius: 6px;
//       transition: background 0.3s;
//     }

//     button:hover {
//       background-color: #0d47a1;
//     }

//     .error {
//       color: red;
//       font-size: 12px;
//       margin-top: 4px;
//     }

//     /* Switch */
//     .switch-container {
//       display: flex;
//       align-items: center;
//       gap: 15px;
//       margin: 20px 0;
//     }

//     .switch {
//       position: relative;
//       display: inline-block;
//       width: 55px;
//       height: 28px;
//     }

//     .switch input {
//       opacity: 0;
//       width: 0;
//       height: 0;
//     }

//     .slider {
//       position: absolute;
//       top: 0; left: 0; right: 0; bottom: 0;
//       cursor: pointer;
//       background-color: #ddd;
//       border-radius: 34px;
//       transition: 0.4s;
//     }

//     .slider:before {
//       position: absolute;
//       content: "";
//       height: 22px;
//       width: 22px;
//       left: 3px;
//       bottom: 3px;
//       background-color: white;
//       border-radius: 50%;
//       transition: 0.4s;
//     }

//     input:checked + .slider {
//       background-color: #82b9e0;
//     }

//     input:checked + .slider:before {
//       transform: translateX(26px);
//     }
//   </style>
// </head>
// <body>
//   <div class="sidebar">
//     <a href="/SysInfo">System Information</a>
//
//      <a href="/RemoteSerConfig">Remote Server Configuration</a>
//     <a href="/INVCONFG">Inverter Configuration</a>
//     <a href="/UUIDSUB">UUID Configuration</a>
//     <a href="/STATUS">Inverter Status</a>
//      <a href="/FAULT1">FT1 Configuration</a>
//     <a href="/FAULT2">FT2 Configuration</a>
//     <a href="/FAULT3">FT3 Configuration</a>
//     <a href="/FAULT4">FT4 Configuration</a>
//     <a href="/FAULT5">FT5 Configuration</a>
//      <a href="#" id="restartButton">Reboot Gateway</a>
//     <a href="/STNFO">Storage Information</a>
//      <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
//   </div>
// <script>
// document.getElementById('restartButton').onclick = (e) => {
//   e.preventDefault();

//   if (confirm("Do you  want to restart the device?")) {
//     // Call restart endpoint
//     fetch('/restart')
//       .then(r => r.text())
//       .then(msg => {
//         alert(msg); // Show "Restarting RMS/Data Logger..."

//         // Wait until device reboots, then go to login page
//         setTimeout(() => {
//           window.location.href = "/Login";
//         }, 5000); // 5 sec boot delay (adjust if needed)
//       })
//       .catch(err => alert("Error: " + err));
//   } else {
//     alert("Restart cancelled.");
//   }
// };
// function confirmLogout(){
//   const logout = confirm("Are you sure you want to log out?");
//   if(logout){
//     alert("you have been logged out!");
//     return true;
//   } else {
//     alert("You have not been logged out!");
//     return false;
//   }
// }
// </script>
//   <!-- Main Content -->
//   <div class="form-container">
//     <h2>SMS CONFIGURATION</h2>
//     <form id="smsForm" method="POST" action="/submit-sms">

//       <!-- Toggle -->
//       <div class="switch-container">
//         <label for="sms-toggle">Send SMS:</label>
//         <label class="switch">
//           <input type="checkbox" id="sms-toggle">
//           <span class="slider"></span>
//         </label>
//       </div>

//       <!-- SMS Settings -->
//       <label for="limits">Max SMS Send Count:</label>
//       <input type="text" id="limits" name="limits" value="{LIMITS}">

//       <label for="limit2">Current SMS Send Count:</label>
//       <input type="text" id="limit2" name="limit2" value="{LIMIT2}">

//       <label for="message">Message:</label>
//       <input type="text" id="message" name="message" value="{MESSAGE}">

//       <label for="number1">Mobile Number:</label>
//       <input type="number" id="number1" name="number1" value="{NUMBER1}">
//       <div id="errorNumber1" class="error"></div>

//       <label for="sms_time">SMS Time:</label>
// <input type="text" id="sms_time" name="sms_time" value="{SMS_TIME}"
// placeholder="hh-mm-ss"> <small style="color:#666; font-size:12px;
// display:block; margin-top:4px;">
//   * Time should be in hh-mm-ss
// </small>
//       <button type="submit">Submit</button>
//     </form>
//   </div>

//   <script>
//     function loadStorageInfo() {
//       fetch("/storage")
//         .then(response => response.json())
//         .then(data => {
//           document.getElementById("usedBytes").textContent = (data.used /
//           1024).toFixed(2); document.getElementById("freeBytes").textContent
//           = (data.free / 1024).toFixed(2);
//           document.getElementById("totalBytes").textContent = (data.total /
//           1024).toFixed(2);
//         });
//     }

//     // Toggle SMS On/Off
//     document.getElementById('sms-toggle').addEventListener('change', function
//     () {
//       const state = this.checked ? "on" : "off";
//       fetch(`/sms/toggle?state=${state}`);
//     });

//     // Form validation + submission
//     document.getElementById('smsForm').addEventListener('submit',
//     function(event) {
//       event.preventDefault();
//       const numberField = document.getElementById('number1');
//       const errorField = document.getElementById('errorNumber1');
//       let valid = true;

//       if (numberField.value.trim() !== '' &&
//       !/^\d{10}$/.test(numberField.value)) {
//         valid = false;
//         errorField.textContent = '* Please enter a valid 10-digit number';
//       } else {
//         errorField.textContent = '';
//       }

//       if (valid) {
//         if (confirm('Do you want to proceed?')) {
//           alert('Configuration saved successfully!');
//           const formData = new FormData(this);
//           fetch('/submit-sms', { method: 'POST', body: formData })
//             .then(response => response.text())
//             .then(data => console.log(data))
//             .catch(error => console.error('Error:', error));
//         }
//       } else {
//         alert('Please fix the errors before proceeding.');
//       }
//     });

//     // Page Init
//     window.onload = () => {
//       loadStorageInfo();
//       fetch("/sms/status")
//         .then(res => res.text())
//         .then(state => {
//           document.getElementById('sms-toggle').checked = (state === "on");
//         });
//     };
//   </script>
// </body>
// </html>
// )rawliteral";

const char *invertorstatus = R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RMS/Data Web Configuration</title>
<style>
    body {
     margin-left: 240px;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #f4f6f9;
  color: #333;
}
.sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }

.main {
  margin-left: 240px;
  padding: 20px;
}

h2 {
  text-align: center;
  margin-bottom: 20px;
}

table {

  border-collapse: collapse;
  margin-bottom: 20px;
  background: #fff;
  box-shadow: 0 2px 5px rgba(0,0,0,0.1);
  border-radius: 8px;
  overflow: hidden;
  table-layout: fixed; 
  width:100%;
}

th, td {
  padding: 10px;
  border-bottom: 1px solid #ddd;
  text-align: center;
  word-wrap: break-word;
}

th {
  background: #516799;
  color: #fff;
}

.singleMode::before {
  content: attr(data-alt);
  display: block;
  text-align: center;
  font-weight: bold;
}
.singleMode > * {
  display: none; 
}

select, 
input[type="text"], 
input[type="number"], 
input[type="checkbox"] {
  padding: 5px;
  border: 1px solid #ccc;
  border-radius: 4px;
  width: 100px;   
  box-sizing: border-box; 
}

.btn-save {
  background: #516799;
  color: white;
  padding: 6px 12px;
  border: none;
  border-radius: 4px;
  cursor: pointer;
  transition: 0.3s;
}

.btn-save:hover {
  background: #334366;
}
.switch-container{display:flex;align-items:center;gap:15px;}
.switch{position:relative;display:inline-block;width:60px;height:36px;}
.switch input{opacity:0;width:0;height:0;}
.slider{position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;background-color:white;transition:0.4s;border-radius:34px;border:1px solid #ccc;}
.slider:before{position:absolute;content: "";height:26px;width:26px;left:4px;bottom:4px;background-color:#ccc;transition:0.4s;border-radius:50%;}
input:checked + .slider {background-color: #334366;}
input:checked + .slider:before{transform:translateX(26px);background-color:white;}
</style>
<script>

function saveReqId_inverter_status() {
    const val = document.getElementById("reqId_invertorstatus").value;
    fetch("/SaveReqId_inverter_status?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })       
        .then(() => alert("Inverter Status Req ID saved successfully!"))
        .catch(err => alert("Error: " + err));
}
function SaveRunhour_inverter_status() {
    const val = document.getElementById("runhour_invertorstatus").value;
    fetch("/SaveRunhour_inverter_status?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })
        .then(() => alert("Inverter Status set successfully!"))
        .catch(err => alert("Error: " + err));
}

function SaveTest() {
    const val = document.getElementById("test").value;
    fetch("/Save_Test?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })
        
        .then(() => alert("Inverter control set successfully!"))
        .catch(err => alert("Error: " + err));
}
function getStatusLabel(code) {
    if (!code) return "";
    switch (code.toLowerCase()) {
        case "on": return "ON";
        case "off": return "OFF";
        case "fault": return "Fult";
        case "other": return "Other";
        case "emergency shut down": return "Emergency Shut Down";
        case "switch en": return "Switch Enabled";
        case "switch dis": return "Switch Disabled";
        default: return code; 
    }
}


function updateMethod(select, rowId) {
    let inputCell = document.getElementById("inputCell-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="inputValue">';
    } else {
        let drop = '<select class="inputValue">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}

function updateMethod2(select, rowId) {
    let inputCell = document.getElementById("inputCell2-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="input2">';
    } else {
        let drop = '<select class="input2">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}


function updateLogic(select, rowId) {
    const extraCols = document.querySelectorAll(".extraCols-" + rowId);

    extraCols.forEach(td => {
        if (!td.dataset.original) td.dataset.original = td.innerHTML;
    });

    if (select.value === "3") {
        extraCols.forEach(td => (td.innerHTML = "-"));
    } else {
        extraCols.forEach(td => (td.innerHTML = td.dataset.original));
    }
}

document.addEventListener("DOMContentLoaded", function () {
    document.querySelectorAll("select.logic").forEach(select => {
        const rowId = select.closest("tr").id.replace("row-", "");
        updateLogic(select, rowId);
        select.addEventListener("change", function () {
            updateLogic(select, rowId);
        });
    });
});


function saveRow(rowId, fixedStatus = "") {
    let row = document.getElementById("row-" + rowId);
    if (!row) {
        alert("Row not found: " + rowId);
        return;
    }

    let isSecondTable = rowId.startsWith("sec");
    let params;

    if (isSecondTable) {
        let regEl = row.querySelector(".reg_1");
        let methodEl = row.querySelector(".method_1");
        let inputEl = row.querySelector("#inputCell-" + rowId + " .inputValue");

        let reg = regEl ? regEl.value : "";
        let method = methodEl ? methodEl.value : "";
        let input = inputEl
            ? inputEl.value
            : row.querySelector("#inputCell-" + rowId).innerText;

        params = new URLSearchParams({
            status_1: fixedStatus,
            reg_1: reg,
            method_1: method,
            input_1: input
        });
    } else {
        let regEl = row.querySelector(".reg");
        let methodEl = row.querySelector(".method");
        let inputEl = row.querySelector("#inputCell-" + rowId + " .inputValue");
        let logicEl = row.querySelector(".logic");
        let reg2El = row.querySelector(".reg2");
        let method2El = row.querySelector(".method2");
        let input2El = row.querySelector("#inputCell2-" + rowId + " .input2");

        let reg = regEl ? regEl.value : "";
        let method = methodEl ? methodEl.value : "";
        let input = inputEl
            ? inputEl.value
            : row.querySelector("#inputCell-" + rowId).innerText;
        let logic = logicEl ? logicEl.value : "";
        let reg2 = reg2El ? reg2El.value : "";
        let method2 = method2El ? method2El.value : "";
        let input2 = input2El
            ? input2El.value
            : row.querySelector("#inputCell2-" + rowId).innerText;

        params = new URLSearchParams({
            status: rowId,
            reg: reg,
            method: method,
            input: input,
            logic: logic,
            reg2: reg2,
            method2: method2,
            input2: input2
        });
    }

    fetch("/save?" + params.toString())
        .then(res => res.text())
        .then(txt => {
           if(isSecondTable){
            const label = getStatusLabel(fixedStatus || txt);
            alert(label + " : Saved Successfully!");
            }
            else{
            const label = getStatusLabel(rowId || txt);
            alert(label + " : Saved Successfully!");
            }
        })
        .catch(err => alert("Error: " + err));
}
</script>



</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
     
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();
  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/api/login1";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};

function confirmLogout(){

const logout = confirm("Are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/api/login1";});
}
else{
alert("you have not been logged out!");
return false;}
}
</script>
<h2>Inverter Status</h2>
<label for="reqId_invertorstatus"><strong>Req ID for Invertor Status:</strong></label>
<select id="reqId_invertorstatus" name="reqId_invertorstatus">
  <option value="1" {reqId_invertorstatus1}>1</option>
  <option value="2" {reqId_invertorstatus2}>2</option>
  <option value="3" {reqId_invertorstatus3}>3</option>
  <option value="4" {reqId_invertorstatus4}>4</option>
  <option value="5" {reqId_invertorstatus5}>5</option>
</select>
<button type="button" onclick="saveReqId_inverter_status()">Save</button>

<label for="runhour_invertorstatus"><strong>Run Hours and Energy :</strong></label>
<select id="runhour_invertorstatus" name="runhour_invertorstatus">
  <option value="0" {runhour_invertorstatus1}>Disable</option>
  <option value="1" {runhour_invertorstatus2}>Enable</option>
</select>
<button type="button" onclick="SaveRunhour_inverter_status()">OK</button>
<table>
    <tr>
        <th>Status</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Logic</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Action</th>
    </tr>

  <tr id="row-off">
    <td>OFF</td>
    <td><input class="reg" type="text" value="{OFF_REG}"></td>
    <td>
        <select class="method" onchange="updateMethod(this,'off')">
            <option value="1" {OFF_VALUE}>Value</option>
            <option value="2" {OFF_BITWISE}>Bitwise</option>
        </select>
    </td>
    <td id="inputCell-off">{OFF_INPUT}</td>
    <td>
        <select class="logic" onchange="updateLogic(this,'off')">
            <option value="1" {OFF_AND}>AND</option>
            <option value="2" {OFF_OR}>OR</option>
            <option value="3" {OFF_SINGLE}>Single Register</option>
        </select>
    </td>

  
    <td class="extraCols-off"{OFF_EXTRA_STYLE}>
        <input type="text" class="extra reg2" value="{OFF_REG2}">
    </td>
    <td class="extraCols-off"{OFF_EXTRA_STYLE}>
        <select class="extra method2" onchange="updateMethod2(this,'off')">
            <option value="1" {OFF_VALUE2}>Value</option>
            <option value="2" {OFF_BITWISE2}>Bitwise</option>
        </select>
    </td>
    <td class="extraCols-off" {OFF_EXTRA_STYLE} id="inputCell2-off">
        {OFF_INPUT2}
    </td>
      <td><button class="btn-save" onclick="saveRow('off')">Save</button></td>
</tr>

  
    <tr id="row-on">
        <td>ON</td>
        <td><input class="reg" type="text" value="{ON_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'on')">
                <option value="1" {ON_VALUE}>Value</option>
                <option value="2" {ON_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-on">{ON_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'on')">
                <option value="1" {ON_AND}>AND</option>
                <option value="2" {ON_OR}>OR</option>
                <option value="3" {ON_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-on" {ON_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{ON_REG2}">
        </td>
        <td class="extraCols-on" {ON_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'on')">
                <option value="1" {ON_VALUE2}>Value</option>
                <option value="2" {ON_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-on" {ON_EXTRA_STYLE} id="inputCell2-on" class="input2">
            {ON_INPUT2}
        </td>
        <td><button class="btn-save" onclick="saveRow('on')">Save</button></td>
    </tr>


    <tr id="row-fault">
        <td>Fault</td>
        <td><input class="reg" type="text" value="{FAULT_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fault')">
                <option value="1" {FAULT_VALUE}>Value</option>
                <option value="2" {FAULT_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fault">{FAULT_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fault')">
                <option value="1" {FAULT_AND}>AND</option>
                <option value="2" {FAULT_OR}>OR</option>
                <option value="3" {FAULT_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fault" {FAULT_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FAULT_REG2}">
        </td>
        <td class="extraCols-fault" {FAULT_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fault')">
                <option value="1" {FAULT_VALUE2}>Value</option>
                <option value="2" {FAULT_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fault" {FAULT_EXTRA_STYLE} id="inputCell2-fault" class="input2">
            {FAULT_INPUT2}
        </td>
        <td><button class="btn-save" onclick="saveRow('fault')">Save</button></td>
    </tr>


    <tr id="row-other">
        <td>Other</td>
        <td><input class="reg" type="text" value="{OTHERS_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'other')">
                <option value="1" {OTHERS_VALUE}>Value</option>
                <option value="2" {OTHERS_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-other">{OTHERS_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'other')">
                <option value="1" {OTHERS_AND}>AND</option>
                <option value="2" {OTHERS_OR}>OR</option>
                <option value="3" {OTHERS_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-other" {OTHERS_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{OTHERS_REG2}">
        </td>
        <td class="extraCols-other" {OTHERS_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'other')">
                <option value="1" {OTHERS_VALUE2}>Value</option>
                <option value="2" {OTHERS_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-other" {OTHERS_EXTRA_STYLE} id="inputCell2-other" class="input2">
            {OTHERS_INPUT2}
        </td>
        <td><button class="btn-save" onclick="saveRow('other')">Save</button></td>
    </tr>
</table>
<h2>Inverter Control</h2>

<label for="test"><strong>Test:</strong></label>
<select id="test" name="test">
  <option value="2" {test2}>OFF</option>
  <option value="1" {test1}>ON</option>
  <option value="3" {test3}>Emergency ShutDown</option>
</select>
<button type="button" onclick="SaveTest()">Submit</button>
<table>
    <tr>
        <th>Status</th>
        <th>Enable/Disable</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Action</th>
    </tr>

    <tr id="row-sec1">
  <td>Switch EN</td>
  <td>
    <label class="switch-container switch" for="switch_en-toggle">
      <input type="checkbox" id="switch_en-toggle">
      <span class="slider"></span>
    </label></td>
<script>
            document.getElementById('switch_en-toggle').addEventListener('change', function () {
      let state = this.checked ? "on" : "off";
      fetch(`/switch_en/toggle?state=${state}`);});
    window.onload = () => {
      fetch("/switch_en/status")
        .then(res => res.text())
        .then(state => {
        document.getElementById('switch_en-toggle').checked = (state === "on"); });};
</script>
    

  <td><input class="reg_1" type="text" value="{SWITCH_EN_REG_1}"></td>
  <td>
    <select class="method_1" onchange="updateMethod(this,'sec1')">
      <option value="1" {SWITCH_EN_VALUE}>Value</option>
      <option value="2" {SWITCH_EN_BITWISE}>Bitwise</option>
    </select>
  </td>
  <td id="inputCell-sec1">{SWITCH_EN_INPUT_1}</td>
  
 
  
  <td><button class="btn-save" onclick="saveRow('sec1','Switch Enable')">Save</button></td>
</tr>
 <tr id="row-sec2">
  <td>Switch DIS</td>
    <td></td>
  <td><input class="reg_1" type="text" value="{SWITCH_DIS_REG_1}"></td>
  <td>
    <select class="method_1" onchange="updateMethod(this,'sec2')">
      <option value="1" {SWITCH_DIS_VALUE}>Value</option>
      <option value="2" {SWITCH_DIS_BITWISE}>Bitwise</option>
    </select>
  </td>
  <td id="inputCell-sec2">{SWITCH_DIS_INPUT_1}</td>
  
 
  
  <td><button class="btn-save" onclick="saveRow('sec2','Switch dis')">Save</button></td>
</tr>

    <tr id="row-sec3">
        <td>ON</td>
        <td></td>
        <td><input class="reg_1" type="text" value="{ON1_REG_1}"></td>
        <td>
            <select class="method_1" onchange="updateMethod(this,'sec3')">
                <option value="1" {ON1_VALUE}>Value</option>
                <option value="2" {ON1_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-sec3">{ON1_INPUT_1}</td>
        <td><button class="btn-save" onclick="saveRow('sec3','on')">Save</button></td>
    </tr>

    <tr id="row-sec4">
        <td>OFF</td>
        <td></td>
        <td><input class="reg_1" type="text" value="{OFF1_REG_1}"></td>
        <td>
            <select class="method_1" onchange="updateMethod(this,'sec4')">
                <option value="1" {OFF1_VALUE}>Value</option>
                <option value="2" {OFF1_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-sec4">{OFF1_INPUT_1}</td>
        <td><button class="btn-save" onclick="saveRow('sec4','off')">Save</button></td>
    </tr>

    <tr id="row-sec5">
        <td>Emergency Shutdown</td>
        <td></td>
        <td><input class="reg_1" type="text" value="{EMERGENCY_SHUTDOWN_REG_1}"></td>
        <td>
            <select class="method_1" onchange="updateMethod(this,'sec5')">
                <option value="1" {EMERGENCY_SHUTDOWN_VALUE}>Value</option>
                <option value="2" {EMERGENCY_SHUTDOWN_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-sec5">{EMERGENCY_SHUTDOWN_INPUT_1}</td>
        <td><button class="btn-save" onclick="saveRow('sec5','Emergency Shutdown')">Save</button></td>
    </tr>
</table>

</body>
</html>
)=====";
const char *invertorFault1 = R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RMS/Data Web Configuration</title>
<style>
    body {
     margin-left: 240px;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #f4f6f9;
  color: #333;
}
.sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }

.main {
  margin-left: 240px;
  padding: 20px;
}

h2 {
  text-align: center;
  margin-bottom: 20px;
}

table {

  border-collapse: collapse;
  margin-bottom: 20px;
  background: #fff;
  box-shadow: 0 2px 5px rgba(0,0,0,0.1);
  border-radius: 8px;
  overflow: hidden;
  table-layout: fixed; 
  width:100%;
}

th, td {
  padding: 10px;
  border-bottom: 1px solid #ddd;
  text-align: center;
  word-wrap: break-word;
}

th {
  background: #516799;
  color: #fff;
}

.singleMode::before {
  content: attr(data-alt);
  display: block;
  text-align: center;
  font-weight: bold;
}
.singleMode > * {
  display: none; 
}

select, 
input[type="text"], 
input[type="number"], 
input[type="checkbox"] {
  padding: 5px;
  border: 1px solid #ccc;
  border-radius: 4px;
  width: 100px;   
  box-sizing: border-box; 
}

.btn-save_fault {
  background: #516799;
  color: white;
  padding: 6px 12px;
  border: none;
  border-radius: 4px;
  cursor: pointer;
  transition: 0.3s;
}

.btn-save_fault:hover {
  background: #334366;
}
  .button:hover {
  background: #334366;
}
.switch-container{display:flex;align-items:center;gap:15px;}
.switch{position:relative;display:inline-block;width:60px;height:36px;}
.switch input{opacity:0;width:0;height:0;}
.slider{position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;background-color:white;transition:0.4s;border-radius:34px;border:1px solid #ccc;}
.slider:before{position:absolute;content: "";height:26px;width:26px;left:4px;bottom:4px;background-color:#ccc;transition:0.4s;border-radius:50%;}
input:checked + .slider {background-color: #334366;}
input:checked + .slider:before{transform:translateX(26px);background-color:white;}
</style>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/Login";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
function confirmLogout(){

const logout = confirm("are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/Login";});
}
else{
alert("you have not been logged out!");
return false;}}

function saveReqId() {
    const val = document.getElementById("reqId_fault1").value;
    fetch("/SaveReqIdFault1?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })
        .then(() => alert("FT1 Req ID saved successfully!"))
        .catch(err => alert("Error: " + err));
}

function getStatusLabel(code) {
    if (!code) return "";
    switch (code.toLowerCase()) {
        case "fl11": return "FL11";
        case "fl10": return "FL10";
        case "fl12": return "FL12";
        case "fl13": return "FL13";
        default: return code; 
    }
}


function updateMethod(select, rowId) {
    let inputCell = document.getElementById("inputCell-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="inputValue">';
    } else {
        let drop = '<select class="inputValue">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}

function updateMethod2(select, rowId) {
    let inputCell = document.getElementById("inputCell2-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="input2">';
    } else {
        let drop = '<select class="input2">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}


function updateLogic(select, rowId) {
    const extraCols = document.querySelectorAll(".extraCols-" + rowId);

    extraCols.forEach(td => {
        if (!td.dataset.original) td.dataset.original = td.innerHTML;
    });

    if (select.value === "3") {
        extraCols.forEach(td => (td.innerHTML = "-"));
    } else {
        extraCols.forEach(td => (td.innerHTML = td.dataset.original));
    }
}

document.addEventListener("DOMContentLoaded", function () {
    document.querySelectorAll("select.logic").forEach(select => {
        const rowId = select.closest("tr").id.replace("row-", "");
        updateLogic(select, rowId);
        select.addEventListener("change", function () {
            updateLogic(select, rowId);
        });
    });
});


function saveRow1(rowId) {
    const row = document.getElementById("row-" + rowId);
    if (!row) {
        alert("Row not found: " + rowId);
        return;
    }


    const regEl     = row.querySelector(".reg");
    const methodEl  = row.querySelector(".method");
    const inputEl   = row.querySelector(`#inputCell-${rowId} .inputValue`);
    const logicEl   = row.querySelector(".logic");
    const reg2El    = row.querySelector(".reg2");
    const method2El = row.querySelector(".method2");
    const input2El  = row.querySelector(`#inputCell2-${rowId} .input2`);

    const reg     = regEl     ? regEl.value     : "";
    const method  = methodEl  ? methodEl.value  : "";
    const input   = inputEl
        ? inputEl.value
        : row.querySelector(`#inputCell-${rowId}`).innerText;

    const logic   = logicEl   ? logicEl.value   : "";
    const reg2    = reg2El    ? reg2El.value    : "";
    const method2 = method2El ? method2El.value : "";
    const input2  = input2El
        ? input2El.value
        : row.querySelector(`#inputCell2-${rowId}`).innerText;

    const params = new URLSearchParams({
        status: rowId,
        reg: reg,
        method: method,
        input: input,
        logic: logic,
        reg2: reg2,
        method2: method2,
        input2: input2
    });
alert("submitting:" +params.toString());
    fetch("/Save1?" + params.toString())
        .then(res => res.text())
        .then(txt => {
            const label = getStatusLabel(rowId || txt);
            alert(label + " : Saved Successfully!");
        })
        .catch(err => alert("Error: " + err));
}
</script>

</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>




<h2>FT1 Configuration</h2>
<label for="reqId_fault1"><strong>Req ID for FT1:</strong></label>
<select id="reqId_fault1" name="reqId_fault1">
  <option value="1" {reqId_fault1_1}>1</option>
  <option value="2" {reqId_fault1_2}>2</option>
  <option value="3" {reqId_fault1_3}>3</option>
  <option value="4" {reqId_fault1_4}>4</option>
  <option value="5" {reqId_fault1_5}>5</option>
</select>
<button type="button" onclick="saveReqId()">Save</button>
<table>
    <tr>
        <th>Status</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Logic</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Action</th>
    </tr>

  <tr id="row-fl10">
    <td>Normal</td>
    <td><input class="reg" type="text" value="{FL10_REG}"></td>
    <td>
        <select class="method" onchange="updateMethod(this,'fl10')">
            <option value="1" {FL10_VALUE}>Value</option>
            <option value="2" {FL10_BITWISE}>Bitwise</option>
        </select>
    </td>
    <td id="inputCell-fl10">{FL10_INPUT}</td>
    <td>
        <select class="logic" onchange="updateLogic(this,'fl10')">
            <option value="1" {FL10_AND}>AND</option>
            <option value="2" {FL10_OR}>OR</option>
            <option value="3" {FL10_SINGLE}>Single Register</option>
        </select>
    </td>

  
    <td class="extraCols-fl10"{FL10_EXTRA_STYLE}>
        <input type="text" class="extra reg2" value="{FL10_REG2}">
    </td>
    <td class="extraCols-fl10"{FL10_EXTRA_STYLE}>
        <select class="extra method2" onchange="updateMethod2(this,'fl10')">
            <option value="1" {FL10_VALUE2}>Value</option>
            <option value="2" {FL10_BITWISE2}>Bitwise</option>
        </select>
    </td>
    <td class="extraCols-fl10" {FL10_EXTRA_STYLE} id="inputCell2-fl10">
        {FL10_INPUT2}
    </td>
      <td><button class="btn-save_fault" onclick="saveRow1('fl10')">Save</button></td>
</tr>

  
    <tr id="row-fl11">
        <td>VAC High</td>
        <td><input class="reg" type="text" value="{FL11_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl11')">
                <option value="1" {FL11_VALUE}>Value</option>
                <option value="2" {FL11_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl11">{FL11_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl11')">
                <option value="1" {FL11_AND}>AND</option>
                <option value="2" {FL11_OR}>OR</option>
                <option value="3" {FL11_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl11" {FL11_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL11_REG2}">
        </td>
        <td class="extraCols-fl11" {FL11_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl11')">
                <option value="1" {FL11_VALUE2}>Value</option>
                <option value="2" {FL11_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl11" {FL11_EXTRA_STYLE} id="inputCell2-fl11" class="input2">
            {FL11_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl11')">Save</button></td>
    </tr>


    <tr id="row-fl12">
        <td>VAC Low</td>
        <td><input class="reg" type="text" value="{FL12_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl12')">
                <option value="1" {FL12_VALUE}>Value</option>
                <option value="2" {FL12_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl12">{FL12_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl12')">
                <option value="1" {FL12_AND}>AND</option>
                <option value="2" {FL12_OR}>OR</option>
                <option value="3" {FL12_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl12" {FL12_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL12_REG2}">
        </td>
        <td class="extraCols-fl12" {FL12_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl12')">
                <option value="1" {FL12_VALUE2}>Value</option>
                <option value="2" {FL12_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl12" {FL12_EXTRA_STYLE} id="inputCell2-fl12" class="input2">
            {FL12_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl12')">Save</button></td>
    </tr>


    <tr id="row-fl13">
        <td>Grid Voltage Fail</td>
        <td><input class="reg" type="text" value="{FL13_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl13')">
                <option value="1" {FL13_VALUE}>Value</option>
                <option value="2" {FL13_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl13">{FL13_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl13')">
                <option value="1" {FL13_AND}>AND</option>
                <option value="2" {FL13_OR}>OR</option>
                <option value="3" {FL13_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl13" {FL13_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL13_REG2}">
        </td>
        <td class="extraCols-fl13" {FL13_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl13')">
                <option value="1" {FL13_VALUE2}>Value</option>
                <option value="2" {FL13_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl13" {FL13_EXTRA_STYLE} id="inputCell2-fl13" class="input2">
            {FL13_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl13')">Save</button></td>
    </tr>

</table>
</body>
</html>
)=====";

const char *invertorFault2 = R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RMS/Data Web Configuration</title>
<style>
    body {
     margin-left: 240px;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #f4f6f9;
  color: #333;
}
.sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }

.main {
  margin-left: 240px;
  padding: 20px;
}

h2 {
  text-align: center;
  margin-bottom: 20px;
}

table {

  border-collapse: collapse;
  margin-bottom: 20px;
  background: #fff;
  box-shadow: 0 2px 5px rgba(0,0,0,0.1);
  border-radius: 8px;
  overflow: hidden;
  table-layout: fixed; 
  width:100%;
}

th, td {
  padding: 10px;
  border-bottom: 1px solid #ddd;
  text-align: center;
  word-wrap: break-word;
}

th {
  background: #516799;
  color: #fff;
}

.singleMode::before {
  content: attr(data-alt);
  display: block;
  text-align: center;
  font-weight: bold;
}
.singleMode > * {
  display: none; 
}

select, 
input[type="text"], 
input[type="number"], 
input[type="checkbox"] {
  padding: 5px;
  border: 1px solid #ccc;
  border-radius: 4px;
  width: 100px;   
  box-sizing: border-box; 
}

.btn-save_fault {
  background: #516799;
  color: white;
  padding: 6px 12px;
  border: none;
  border-radius: 4px;
  cursor: pointer;
  transition: 0.3s;
}

.btn-save_fault:hover {
  background: #334366;
}
</style>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/Login";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
function confirmLogout(){

const logout = confirm("are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/Login";});
}
else{
alert("you have not been logged out!");
return false;}}

function saveReqId() {
    const val = document.getElementById("reqId_fault2").value;
    fetch("/SaveReqIdFault2?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })
        .then(() => alert(" FT2 Req ID saved successfully!"))
        .catch(err => alert("Error: " + err));
}
function getStatusLabel(code) {
    if (!code) return "";
    switch (code.toLowerCase()) {
        case "fl21": return "FL21";
        case "fl20": return "FL20";
        case "fl22": return "FL22";
        default: return code; 
    }
}


function updateMethod(select, rowId) {
    let inputCell = document.getElementById("inputCell-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="inputValue">';
    } else {
        let drop = '<select class="inputValue">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}

function updateMethod2(select, rowId) {
    let inputCell = document.getElementById("inputCell2-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="input2">';
    } else {
        let drop = '<select class="input2">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}


function updateLogic(select, rowId) {
    const extraCols = document.querySelectorAll(".extraCols-" + rowId);

    extraCols.forEach(td => {
        if (!td.dataset.original) td.dataset.original = td.innerHTML;
    });

    if (select.value === "3") {
        extraCols.forEach(td => (td.innerHTML = "-"));
    } else {
        extraCols.forEach(td => (td.innerHTML = td.dataset.original));
    }
}

document.addEventListener("DOMContentLoaded", function () {
    document.querySelectorAll("select.logic").forEach(select => {
        const rowId = select.closest("tr").id.replace("row-", "");
        updateLogic(select, rowId);
        select.addEventListener("change", function () {
            updateLogic(select, rowId);
        });
    });
});


function saveRow1(rowId) {
    const row = document.getElementById("row-" + rowId);
    if (!row) {
        alert("Row not found: " + rowId);
        return;
    }


    const regEl     = row.querySelector(".reg");
    const methodEl  = row.querySelector(".method");
    const inputEl   = row.querySelector(`#inputCell-${rowId} .inputValue`);
    const logicEl   = row.querySelector(".logic");
    const reg2El    = row.querySelector(".reg2");
    const method2El = row.querySelector(".method2");
    const input2El  = row.querySelector(`#inputCell2-${rowId} .input2`);

    const reg     = regEl     ? regEl.value     : "";
    const method  = methodEl  ? methodEl.value  : "";
    const input   = inputEl
        ? inputEl.value
        : row.querySelector(`#inputCell-${rowId}`).innerText;

    const logic   = logicEl   ? logicEl.value   : "";
    const reg2    = reg2El    ? reg2El.value    : "";
    const method2 = method2El ? method2El.value : "";
    const input2  = input2El
        ? input2El.value
        : row.querySelector(`#inputCell2-${rowId}`).innerText;

    const params = new URLSearchParams({
        status: rowId,
        reg: reg,
        method: method,
        input: input,
        logic: logic,
        reg2: reg2,
        method2: method2,
        input2: input2
    });

    fetch("/Save2?" + params.toString())
        .then(res => res.text())
        .then(txt => {
            const label = getStatusLabel(rowId || txt);
            alert(label + " : Saved Successfully!");
        })
        .catch(err => alert("Error: " + err));
}
</script>

</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
      
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>



<h2>FT2 Configuration</h2>
<label for="reqId_fault2"><strong>Req ID for FT2:</strong></label>
<select id="reqId_fault2" name="reqId_fault2">
  <option value="1" {reqId_fault2_1}>1</option>
  <option value="2" {reqId_fault2_2}>2</option>
  <option value="3" {reqId_fault2_3}>3</option>
  <option value="4" {reqId_fault2_4}>4</option>
  <option value="5" {reqId_fault2_5}>5</option>
</select>
<button type="button" onclick="saveReqId()">Save</button>

<table>
    <tr>
        <th>Status</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Logic</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Action</th>
    </tr>

  <tr id="row-fl20">
    <td>Normal</td>
    <td><input class="reg" type="text" value="{FL20_REG}"></td>
    <td>
        <select class="method" onchange="updateMethod(this,'fl20')">
            <option value="1" {FL20_VALUE}>Value</option>
            <option value="2" {FL20_BITWISE}>Bitwise</option>
        </select>
    </td>
    <td id="inputCell-fl20">{FL20_INPUT}</td>
    <td>
        <select class="logic" onchange="updateLogic(this,'fl20')">
            <option value="1" {FL20_AND}>AND</option>
            <option value="2" {FL20_OR}>OR</option>
            <option value="3" {FL20_SINGLE}>Single Register</option>
        </select>
    </td>

  
    <td class="extraCols-fl20"{FL20_EXTRA_STYLE}>
        <input type="text" class="extra reg2" value="{FL20_REG2}">
    </td>
    <td class="extraCols-fl20"{FL20_EXTRA_STYLE}>
        <select class="extra method2" onchange="updateMethod2(this,'fl20')">
            <option value="1" {FL20_VALUE2}>Value</option>
            <option value="2" {FL20_BITWISE2}>Bitwise</option>
        </select>
    </td>
    <td class="extraCols-fl20" {FL20_EXTRA_STYLE} id="inputCell2-fl20">
        {FL20_INPUT2}
    </td>
      <td><button class="btn-save_fault" onclick="saveRow1('fl20')">Save</button></td>
</tr>

  
    <tr id="row-fl21">
        <td>Frequancy High</td>
        <td><input class="reg" type="text" value="{FL21_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl21')">
                <option value="1" {FL21_VALUE}>Value</option>
                <option value="2" {FL21_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl21">{FL21_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl21')">
                <option value="1" {FL21_AND}>AND</option>
                <option value="2" {FL21_OR}>OR</option>
                <option value="3" {FL21_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl21" {FL21_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL21_REG2}">
        </td>
        <td class="extraCols-fl21" {FL21_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl21')">
                <option value="1" {FL21_VALUE2}>Value</option>
                <option value="2" {FL21_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl21" {FL21_EXTRA_STYLE} id="inputCell2-fl21" class="input2">
            {FL21_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl21')">Save</button></td>
    </tr>


    <tr id="row-fl22">
        <td>Frequancy Low</td>
        <td><input class="reg" type="text" value="{FL22_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl22')">
                <option value="1" {FL22_VALUE}>Value</option>
                <option value="2" {FL22_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl22">{FL22_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl22')">
                <option value="1" {FL22_AND}>AND</option>
                <option value="2" {FL22_OR}>OR</option>
                <option value="3" {FL22_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl22" {FL22_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL22_REG2}">
        </td>
        <td class="extraCols-fl22" {FL22_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl22')">
                <option value="1" {FL22_VALUE2}>Value</option>
                <option value="2" {FL22_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl22" {FL22_EXTRA_STYLE} id="inputCell2-fl22" class="input2">
            {FL22_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl22')">Save</button></td>
    </tr> 
</table>

</body>
</html>
)=====";

const char *invertorFault3 = R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RMS/Data Web Configuration</title>
<style>
    body {
     margin-left: 240px;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #f4f6f9;
  color: #333;
}
.sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }

h2 {
  text-align: center;
  margin-bottom: 20px;
}

table {

  border-collapse: collapse;
  margin-bottom: 20px;
  background: #fff;
  box-shadow: 0 2px 5px rgba(0,0,0,0.1);
  border-radius: 8px;
  overflow: hidden;
  table-layout: fixed; 
  width:100%;
}

th, td {
  padding: 10px;
  border-bottom: 1px solid #ddd;
  text-align: center;
  word-wrap: break-word;
}

th {
  background: #516799;
  color: #fff;
}

.singleMode::before {
  content: attr(data-alt);
  display: block;
  text-align: center;
  font-weight: bold;
}
.singleMode > * {
  display: none; 
}

select, 
input[type="text"], 
input[type="number"], 
input[type="checkbox"] {
  padding: 5px;
  border: 1px solid #ccc;
  border-radius: 4px;
  width: 100px;   
  box-sizing: border-box; 
}
.main {
  margin-left: 240px;
  padding: 20px;
}
.btn-save_fault {
  background: #516799;
  color: white;
  padding: 6px 12px;
  border: none;
  border-radius: 4px;
  cursor: pointer;
  transition: 0.3s;
}

.btn-save_fault:hover {
  background: #334366;
}
</style>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/Login";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
function confirmLogout(){

const logout = confirm("are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/Login";});
}
else{
alert("you have not been logged out!");
return false;}}

function saveReqId() {
    const val = document.getElementById("reqId_fault3").value;
    fetch("/SaveReqIdFault3?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })
        .then(() => alert("FT3 Req ID saved successfully!"))
        .catch(err => alert("Error: " + err));
}
function getStatusLabel(code) {
    if (!code) return "";
    switch (code.toLowerCase()) {
        case "fl31": return "FL31";
        case "fl30": return "FL30";
        case "fl32": return "FL32";
        case "fl33": return "FL33";
        case "fl34": return "FL34";
        default: return code; 
    }
}


function updateMethod(select, rowId) {
    let inputCell = document.getElementById("inputCell-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="inputValue">';
    } else {
        let drop = '<select class="inputValue">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}

function updateMethod2(select, rowId) {
    let inputCell = document.getElementById("inputCell2-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="input2">';
    } else {
        let drop = '<select class="input2">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}


function updateLogic(select, rowId) {
    const extraCols = document.querySelectorAll(".extraCols-" + rowId);

    extraCols.forEach(td => {
        if (!td.dataset.original) td.dataset.original = td.innerHTML;
    });

    if (select.value === "3") {
        extraCols.forEach(td => (td.innerHTML = "-"));
    } else {
        extraCols.forEach(td => (td.innerHTML = td.dataset.original));
    }
}

document.addEventListener("DOMContentLoaded", function () {
    document.querySelectorAll("select.logic").forEach(select => {
        const rowId = select.closest("tr").id.replace("row-", "");
        updateLogic(select, rowId);
        select.addEventListener("change", function () {
            updateLogic(select, rowId);
        });
    });
});


function saveRow1(rowId) {
    const row = document.getElementById("row-" + rowId);
    if (!row) {
        alert("Row not found: " + rowId);
        return;
    }


    const regEl     = row.querySelector(".reg");
    const methodEl  = row.querySelector(".method");
    const inputEl   = row.querySelector(`#inputCell-${rowId} .inputValue`);
    const logicEl   = row.querySelector(".logic");
    const reg2El    = row.querySelector(".reg2");
    const method2El = row.querySelector(".method2");
    const input2El  = row.querySelector(`#inputCell2-${rowId} .input2`);

    const reg     = regEl     ? regEl.value     : "";
    const method  = methodEl  ? methodEl.value  : "";
    const input   = inputEl
        ? inputEl.value
        : row.querySelector(`#inputCell-${rowId}`).innerText;

    const logic   = logicEl   ? logicEl.value   : "";
    const reg2    = reg2El    ? reg2El.value    : "";
    const method2 = method2El ? method2El.value : "";
    const input2  = input2El
        ? input2El.value
        : row.querySelector(`#inputCell2-${rowId}`).innerText;

    const params = new URLSearchParams({
        status: rowId,
        reg: reg,
        method: method,
        input: input,
        logic: logic,
        reg2: reg2,
        method2: method2,
        input2: input2
    });

    fetch("/Save3?" + params.toString())
        .then(res => res.text())
        .then(txt => {
            const label = getStatusLabel(rowId || txt);
            alert(label + " : Saved Successfully!");
        })
        .catch(err => alert("Error: " + err));
}
</script>

</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>



<h2>FT3 Configuration</h2>
<label for="reqId_fault3"><strong>Req ID for FT3:</strong></label>
<select id="reqId_fault3" name="reqId_fault3">
  <option value="1" {reqId_fault3_1}>1</option>
  <option value="2" {reqId_fault3_2}>2</option>
  <option value="3" {reqId_fault3_3}>3</option>
  <option value="4" {reqId_fault3_4}>4</option>
  <option value="5" {reqId_fault3_5}>5</option>
</select>
<button type="button" onclick="saveReqId()">Save</button>


<table>
    <tr>
        <th>Status</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Logic</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Action</th>
    </tr>

  <tr id="row-fl30">
    <td>Normal</td>
    <td><input class="reg" type="text" value="{FL30_REG}"></td>
    <td>
        <select class="method" onchange="updateMethod(this,'fl30')">
            <option value="1" {FL30_VALUE}>Value</option>
            <option value="2" {FL30_BITWISE}>Bitwise</option>
        </select>
    </td>
    <td id="inputCell-fl30">{FL30_INPUT}</td>
    <td>
        <select class="logic" onchange="updateLogic(this,'fl30')">
            <option value="1" {FL30_AND}>AND</option>
            <option value="2" {FL30_OR}>OR</option>
            <option value="3" {FL30_SINGLE}>Single Register</option>
        </select>
    </td>

  
    <td class="extraCols-fl30"{FL30_EXTRA_STYLE}>
        <input type="text" class="extra reg2" value="{FL30_REG2}">
    </td>
    <td class="extraCols-fl30"{FL30_EXTRA_STYLE}>
        <select class="extra method2" onchange="updateMethod2(this,'fl30')">
            <option value="1" {FL30_VALUE2}>Value</option>
            <option value="2" {FL30_BITWISE2}>Bitwise</option>
        </select>
    </td>
    <td class="extraCols-fl30" {FL30_EXTRA_STYLE} id="inputCell2-fl30">
        {FL30_INPUT2}
    </td>
      <td><button class="btn-save_fault" onclick="saveRow1('fl30')">Save</button></td>
</tr>

  
    <tr id="row-fl31">
        <td>AC Output Over Load</td>
        <td><input class="reg" type="text" value="{FL31_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl31')">
                <option value="1" {FL31_VALUE}>Value</option>
                <option value="2" {FL31_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl31">{FL31_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl31')">
                <option value="1" {FL31_AND}>AND</option>
                <option value="2" {FL31_OR}>OR</option>
                <option value="3" {FL31_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl31" {FL31_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL31_REG2}">
        </td>
        <td class="extraCols-fl31" {FL31_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl31')">
                <option value="1" {FL31_VALUE2}>Value</option>
                <option value="2" {FL31_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl31" {FL31_EXTRA_STYLE} id="inputCell2-fl31" class="input2">
            {FL31_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl31')">Save</button></td>
    </tr>


    <tr id="row-fl32">
        <td>PV Short Circuit</td>
        <td><input class="reg" type="text" value="{FL32_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl32')">
                <option value="1" {FL32_VALUE}>Value</option>
                <option value="2" {FL32_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl32">{FL32_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl32')">
                <option value="1" {FL32_AND}>AND</option>
                <option value="2" {FL32_OR}>OR</option>
                <option value="3" {FL32_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl32" {FL32_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL32_REG2}">
        </td>
        <td class="extraCols-fl32" {FL32_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl32')">
                <option value="1" {FL32_VALUE2}>Value</option>
                <option value="2" {FL32_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl32" {FL32_EXTRA_STYLE} id="inputCell2-fl32" class="input2">
            {FL32_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl32')">Save</button></td>
    </tr>


    <tr id="row-fl33">
        <td>AC Short Circuit fault</td>
        <td><input class="reg" type="text" value="{FL33_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl33')">
                <option value="1" {FL33_VALUE}>Value</option>
                <option value="2" {FL33_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl33">{FL33_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl33')">
                <option value="1" {FL33_AND}>AND</option>
                <option value="2" {FL33_OR}>OR</option>
                <option value="3" {FL33_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl33" {FL33_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL33_REG2}">
        </td>
        <td class="extraCols-fl33" {FL33_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl33')">
                <option value="1" {FL33_VALUE2}>Value</option>
                <option value="2" {FL33_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl33" {FL33_EXTRA_STYLE} id="inputCell2-fl33" class="input2">
            {FL33_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl33')">Save</button></td>
    </tr>

        <tr id="row-fl34">
        <td>Leakage Current High</td>
        <td><input class="reg" type="text" value="{FL34_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl34')">
                <option value="1" {FL34_VALUE}>Value</option>
                <option value="2" {FL34_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl34">{FL34_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl34')">
                <option value="1" {FL34_AND}>AND</option>
                <option value="2" {FL34_OR}>OR</option>
                <option value="3" {FL34_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl34" {FL34_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL34_REG2}">
        </td>
        <td class="extraCols-fl34" {FL34_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl34')">
                <option value="1" {FL34_VALUE2}>Value</option>
                <option value="2" {FL34_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl34" {FL34_EXTRA_STYLE} id="inputCell2-fl34" class="input2">
            {FL34_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl34')">Save</button></td>
    </tr>  
</table>
</body>
</html>
)=====";

const char *invertorFault4 = R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RMS/Data Web Configuration</title>
<style>
    body {
     margin-left: 240px;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #f4f6f9;
  color: #333;
}
.sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }

.main {
  margin-left: 240px;
  padding: 20px;
}

h2 {
  text-align: center;
  margin-bottom: 20px;
}

table {
  border-collapse: collapse;
  margin-bottom: 20px;
  background: #fff;
  box-shadow: 0 2px 5px rgba(0,0,0,0.1);
  border-radius: 8px;
  overflow: hidden;
  table-layout: fixed; 
  width:100%;
}

th, td {
  padding: 10px;
  border-bottom: 1px solid #ddd;
  text-align: center;
  word-wrap: break-word;
}

th {
  background: #516799;
  color: #fff;
}

.singleMode::before {
  content: attr(data-alt);
  display: block;
  text-align: center;
  font-weight: bold;
}
.singleMode > * {
  display: none; 
}

select, 
input[type="text"], 
input[type="number"], 
input[type="checkbox"] {
  padding: 5px;
  border: 1px solid #ccc;
  border-radius: 4px;
  width: 100px;   
  box-sizing: border-box; 
}

.btn-save_fault {
  background: #516799;
  color: white;
  padding: 6px 12px;
  border: none;
  border-radius: 4px;
  cursor: pointer;
  transition: 0.3s;
}

.btn-save_fault:hover {
  background: #334366;
}
.switch-container{display:flex;align-items:center;gap:45px;}
.switch{position:relative;display:inline-block;width:60px;height:36px;}
.switch input{opacity:0;width:0;height:0;}
.slider{position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;background-color:white;transition:0.4s;border-radius:34px;border:1px solid #ccc;}
.slider:before{position:absolute;content: "";height:26px;width:26px;left:4px;bottom:4px;background-color:#ccc;transition:0.4s;border-radius:50%;}
input:checked + .slider {background-color: #334366;}
input:checked + .slider:before{transform:translateX(26px);background-color:white;}
</style>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/Login";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
function confirmLogout(){

const logout = confirm("are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/Login";});
}
else{
alert("you have not been logged out!");
return false;}}

function saveReqId() {
    const val = document.getElementById("reqId_fault4").value;
    fetch("/SaveReqIdFault4?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })
        .then(() => alert("FT4 Req ID saved successfully!"))
        .catch(err => alert("Error: " + err));
}
function getStatusLabel(code) {
    if (!code) return "";
    switch (code.toLowerCase()) {
        case "fl41": return "FL41";
        case "fl40": return "FL40";
        default: return code; 
    }
}


function updateMethod(select, rowId) {
    let inputCell = document.getElementById("inputCell-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="inputValue">';
    } else {
        let drop = '<select class="inputValue">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}

function updateMethod2(select, rowId) {
    let inputCell = document.getElementById("inputCell2-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="input2">';
    } else {
        let drop = '<select class="input2">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}


function updateLogic(select, rowId) {
    const extraCols = document.querySelectorAll(".extraCols-" + rowId);

    extraCols.forEach(td => {
        if (!td.dataset.original) td.dataset.original = td.innerHTML;
    });

    if (select.value === "3") {
        extraCols.forEach(td => (td.innerHTML = "-"));
    } else {
        extraCols.forEach(td => (td.innerHTML = td.dataset.original));
    }
}

document.addEventListener("DOMContentLoaded", function () {
    document.querySelectorAll("select.logic").forEach(select => {
        const rowId = select.closest("tr").id.replace("row-", "");
        updateLogic(select, rowId);
        select.addEventListener("change", function () {
            updateLogic(select, rowId);
        });
    });
});


function saveRow1(rowId) {
    const row = document.getElementById("row-" + rowId);
    if (!row) {
        alert("Row not found: " + rowId);
        return;
    }


    const regEl     = row.querySelector(".reg");
    const methodEl  = row.querySelector(".method");
    const inputEl   = row.querySelector(`#inputCell-${rowId} .inputValue`);
    const logicEl   = row.querySelector(".logic");
    const reg2El    = row.querySelector(".reg2");
    const method2El = row.querySelector(".method2");
    const input2El  = row.querySelector(`#inputCell2-${rowId} .input2`);

    const reg     = regEl     ? regEl.value     : "";
    const method  = methodEl  ? methodEl.value  : "";
    const input   = inputEl
        ? inputEl.value
        : row.querySelector(`#inputCell-${rowId}`).innerText;

    const logic   = logicEl   ? logicEl.value   : "";
    const reg2    = reg2El    ? reg2El.value    : "";
    const method2 = method2El ? method2El.value : "";
    const input2  = input2El
        ? input2El.value
        : row.querySelector(`#inputCell2-${rowId}`).innerText;

    const params = new URLSearchParams({
        status: rowId,
        reg: reg,
        method: method,
        input: input,
        logic: logic,
        reg2: reg2,
        method2: method2,
        input2: input2
    });

    fetch("/Save4?" + params.toString())
        .then(res => res.text())
        .then(txt => {
            const label = getStatusLabel(rowId || txt);
            alert(label + " : Saved Successfully!");
        })
        .catch(err => alert("Error: " + err));
}
</script>
</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
     
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>



<h2>FT4 Configuration</h2>
<label for="reqId_fault4"><strong>Req ID for FT4:</strong></label>
<select id="reqId_fault4" name="reqId_fault4">
  <option value="1" {reqId_fault4_1}>1</option>
  <option value="2" {reqId_fault4_2}>2</option>
  <option value="3" {reqId_fault4_3}>3</option>
  <option value="4" {reqId_fault4_4}>4</option>
  <option value="5" {reqId_fault4_5}>5</option>
</select>
<button type="button" onclick="saveReqId()">Save</button>

<table>
    <tr>
        <th>Status</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Logic</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Action</th>
    </tr>

  <tr id="row-fl40">
    <td>Normal</td>
    <td><input class="reg" type="text" value="{FL40_REG}"></td>
    <td>
        <select class="method" onchange="updateMethod(this,'fl40')">
            <option value="1" {FL40_VALUE}>Value</option>
            <option value="2" {FL40_BITWISE}>Bitwise</option>
        </select>
    </td>
    <td id="inputCell-fl40">{FL40_INPUT}</td>
    <td>
        <select class="logic" onchange="updateLogic(this,'fl40')">
            <option value="1" {FL40_AND}>AND</option>
            <option value="2" {FL40_OR}>OR</option>
            <option value="3" {FL40_SINGLE}>Single Register</option>
        </select>
    </td>

  
    <td class="extraCols-fl40"{FL40_EXTRA_STYLE}>
        <input type="text" class="extra reg2" value="{FL40_REG2}">
    </td>
    <td class="extraCols-fl40"{FL40_EXTRA_STYLE}>
        <select class="extra method2" onchange="updateMethod2(this,'fl40')">
            <option value="1" {FL40_VALUE2}>Value</option>
            <option value="2" {FL40_BITWISE2}>Bitwise</option>
        </select>
    </td>
    <td class="extraCols-fl40" {FL40_EXTRA_STYLE} id="inputCell2-fl40">
        {FL40_INPUT2}
    </td>
      <td><button class="btn-save_fault" onclick="saveRow1('fl40')">Save</button></td>
</tr>

  
    <tr id="row-fl41">
        <td>High Temperature</td>
        <td><input class="reg" type="text" value="{FL41_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl41')">
                <option value="1" {FL41_VALUE}>Value</option>
                <option value="2" {FL41_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl41">{FL41_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl41')">
                <option value="1" {FL41_AND}>AND</option>
                <option value="2" {FL41_OR}>OR</option>
                <option value="3" {FL41_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl41" {FL41_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL41_REG2}">
        </td>
        <td class="extraCols-fl41" {FL41_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl41')">
                <option value="1" {FL41_VALUE2}>Value</option>
                <option value="2" {FL41_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl41" {FL41_EXTRA_STYLE} id="inputCell2-fl41" class="input2">
            {FL41_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl41')">Save</button></td>
    </tr>
</table>
</body>
</html>
)=====";

const char *invertorFault5 = R"=====(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RMS/Data Web Configuration</title>
<style>

    body {
     margin-left: 240px;
  padding: 20px;
  font-family: Arial, sans-serif;
  background: #f4f6f9;
  color: #333;
}
.sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }

.main {
  margin-left: 240px;
  padding: 20px;
}

h2 {
  text-align: center;
  margin-bottom: 20px;
}

table {
  border-collapse: collapse;
  margin-bottom: 20px;
  background: #fff;
  box-shadow: 0 2px 5px rgba(0,0,0,0.1);
  border-radius: 8px;
  overflow: hidden;
  table-layout: fixed; 
  width:100%;
}

th, td {
  padding: 10px;
  border-bottom: 1px solid #ddd;
  text-align: center;
  word-wrap: break-word;
}

th {
  background: #516799;
  color: #fff;
}

.singleMode::before {
  content: attr(data-alt);
  display: block;
  text-align: center;
  font-weight: bold;
}
.singleMode > * {
  display: none; 
}

select, 
input[type="text"], 
input[type="number"], 
input[type="checkbox"] {
  padding: 5px;
  border: 1px solid #ccc;
  border-radius: 4px;
  width: 100px;   
  box-sizing: border-box; 
}

.btn-save_fault {
  background: #516799;
  color: white;
  padding: 6px 12px;
  border: none;
  border-radius: 4px;
  cursor: pointer;
  transition: 0.3s;
}

.btn-save_fault:hover {
  background: #334366;
}
</style>
<script>
document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/Login";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};

function confirmLogout(){

const logout = confirm("are you sure you want to log out?");
if(logout){
alert("you have been logged out!");
fetch("/Logout").then(()=> {
window.location.href = "/Login";});
}
else{
alert("you have not been logged out!");
return false;}}

function saveReqId() {
    const val = document.getElementById("reqId_fault5").value;
    fetch("/SaveReqIdFault5?val=" + encodeURIComponent(val))
        .then(res => {
            if (!res.ok) throw new Error("HTTP " + res.status);
            return res.text();
        })
        .then(() => alert("FT5 Req ID saved successfully!"))
        .catch(err => alert("Error: " + err));
}
function getStatusLabel(code) {
    if (!code) return "";
    switch (code.toLowerCase()) {
        case "fl51": return "FL51";
        case "fl50": return "FL50";
        default: return code; 
    }
}


function updateMethod(select, rowId) {
    let inputCell = document.getElementById("inputCell-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="inputValue">';
    } else {
        let drop = '<select class="inputValue">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}

function updateMethod2(select, rowId) {
    let inputCell = document.getElementById("inputCell2-" + rowId);
    if (select.value === "1") {
        inputCell.innerHTML =
            '<input type="text" placeholder="Enter value" class="input2">';
    } else {
        let drop = '<select class="input2">';
        for (let i = 0; i <= 15; i++) drop += `<option>${i}</option>`;
        drop += "</select>";
        inputCell.innerHTML = drop;
    }
}


function updateLogic(select, rowId) {
    const extraCols = document.querySelectorAll(".extraCols-" + rowId);

    extraCols.forEach(td => {
        if (!td.dataset.original) td.dataset.original = td.innerHTML;
    });

    if (select.value === "3") {
        extraCols.forEach(td => (td.innerHTML = "-"));
    } else {
        extraCols.forEach(td => (td.innerHTML = td.dataset.original));
    }
}

document.addEventListener("DOMContentLoaded", function () {
    document.querySelectorAll("select.logic").forEach(select => {
        const rowId = select.closest("tr").id.replace("row-", "");
        updateLogic(select, rowId);
        select.addEventListener("change", function () {
            updateLogic(select, rowId);
        });
    });
});


function saveRow1(rowId) {
    const row = document.getElementById("row-" + rowId);
    if (!row) {
        alert("Row not found: " + rowId);
        return;
    }


    const regEl     = row.querySelector(".reg");
    const methodEl  = row.querySelector(".method");
    const inputEl   = row.querySelector(`#inputCell-${rowId} .inputValue`);
    const logicEl   = row.querySelector(".logic");
    const reg2El    = row.querySelector(".reg2");
    const method2El = row.querySelector(".method2");
    const input2El  = row.querySelector(`#inputCell2-${rowId} .input2`);

    const reg     = regEl     ? regEl.value     : "";
    const method  = methodEl  ? methodEl.value  : "";
    const input   = inputEl
        ? inputEl.value
        : row.querySelector(`#inputCell-${rowId}`).innerText;

    const logic   = logicEl   ? logicEl.value   : "";
    const reg2    = reg2El    ? reg2El.value    : "";
    const method2 = method2El ? method2El.value : "";
    const input2  = input2El
        ? input2El.value
        : row.querySelector(`#inputCell2-${rowId}`).innerText;

    const params = new URLSearchParams({
        status: rowId,
        reg: reg,
        method: method,
        input: input,
        logic: logic,
        reg2: reg2,
        method2: method2,
        input2: input2
    });

    fetch("/Save5?" + params.toString())
        .then(res => res.text())
        .then(txt => {
            const label = getStatusLabel(rowId || txt);
            alert(label + " : Saved Successfully!");
        })
        .catch(err => alert("Error: " + err));
}
</script>

</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
     
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>



<h2>FT5 Configuration</h2>
<label for="reqId_fault5"><strong>Req ID for FT5:</strong></label>
<select id="reqId_fault5" name="reqId_fault5">
  <option value="1" {reqId_fault5_1}>1</option>
  <option value="2" {reqId_fault5_2}>2</option>
  <option value="3" {reqId_fault5_3}>3</option>
  <option value="4" {reqId_fault5_4}>4</option>
  <option value="5" {reqId_fault5_5}>5</option>
</select>
<button type="button" onclick="saveReqId()">Save</button>
<table>
    <tr>
        <th>Status</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Logic</th>
        <th>Register</th>
        <th>Method</th>
        <th>Input</th>
        <th>Action</th>
    </tr>

  <tr id="row-fl50">
    <td>Normal</td>
    <td><input class="reg" type="text" value="{FL50_REG}"></td>
    <td>
        <select class="method" onchange="updateMethod(this,'fl50')">
            <option value="1" {FL50_VALUE}>Value</option>
            <option value="2" {FL50_BITWISE}>Bitwise</option>
        </select>
    </td>
    <td id="inputCell-fl50">{FL50_INPUT}</td>
    <td>
        <select class="logic" onchange="updateLogic(this,'fl50')">
            <option value="1" {FL50_AND}>AND</option>
            <option value="2" {FL50_OR}>OR</option>
            <option value="3" {FL50_SINGLE}>Single Register</option>
        </select>
    </td>

  
    <td class="extraCols-fl50"{FL50_EXTRA_STYLE}>
        <input type="text" class="extra reg2" value="{FL50_REG2}">
    </td>
    <td class="extraCols-fl50"{FL50_EXTRA_STYLE}>
        <select class="extra method2" onchange="updateMethod2(this,'fl50')">
            <option value="1" {FL50_VALUE2}>Value</option>
            <option value="2" {FL50_BITWISE2}>Bitwise</option>
        </select>
    </td>
    <td class="extraCols-fl50" {FL50_EXTRA_STYLE} id="inputCell2-fl50">
        {FL50_INPUT2}
    </td>
      <td><button class="btn-save_fault" onclick="saveRow1('fl50')">Save</button></td>
</tr>

  
    <tr id="row-fl51">
        <td>Other Fault</td>
        <td><input class="reg" type="text" value="{FL51_REG}"></td>
        <td>
            <select class="method" onchange="updateMethod(this,'fl51')">
                <option value="1" {FL51_VALUE}>Value</option>
                <option value="2" {FL51_BITWISE}>Bitwise</option>
            </select>
        </td>
        <td id="inputCell-fl51">{FL51_INPUT}</td>
        <td>
            <select class="logic" onchange="updateLogic(this,'fl51')">
                <option value="1" {FL51_AND}>AND</option>
                <option value="2" {FL51_OR}>OR</option>
                <option value="3" {FL51_SINGLE}>Single Register</option>
            </select>
        </td>
        <td class="extraCols-fl51" {FL51_EXTRA_STYLE}>
            <input type="text" class="extra reg2" value="{FL51_REG2}">
        </td>
        <td class="extraCols-fl51" {FL51_EXTRA_STYLE}>
            <select class="extra method2" onchange="updateMethod2(this,'fl51')">
                <option value="1" {FL51_VALUE2}>Value</option>
                <option value="2" {FL51_BITWISE2}>Bitwise</option>
            </select>
        </td>
        <td class="extraCols-fl51" {FL51_EXTRA_STYLE} id="inputCell2-fl51" class="input2">
            {FL51_INPUT2}
        </td>
        <td><button class="btn-save_fault" onclick="saveRow1('fl51')">Save</button></td>
    </tr>
</table>
</body>
</html>
)=====";
const char *htmlContentfile = R"=====( 
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
 <title>RMS/Data Web Configuration</title>
  <style>
   body { font-family: Arial, sans-serif; background-color: #f4f4f9; border: 2px solid #516799;margin: 0; border-radius: 8px; box-shadow: 0 4px 12px rgba(0, 0, 0, 0.2);}
    .form-container {background-color: #f2f2f2;; padding: 20px; margin: 50px 250px; border-radius: 10px; box-shadow: 0px 0px 10px rgba(0, 0, 0, 0.1); }
    label { font-size: 16px; font-weight: bold;margin: 10px 0 5px;display: block; }
    button {cursor: pointer;padding: 10px 20px; margin: 10px;font-size: 14px; background-color: #516799;; color: white; border: none; border-radius: 5px; }
    button:hover { background-color:  #0d47a1;}
   h2 { text-align: center; color: #333; } 
    table{width:80%;table-layout:fixed;font-size:14px;}
    col:nth-child(1){ width:30%;}
    col:nth-child(2){ width:20%;}
    col:nth-child(3){ width:30%;}
    th,td{overflow:hidden;text-overflow: ellipsis;white-space:nowrap;padding:8px; text-align:left;}  
    input[type="submit"] {margin: 10px;}
    /* Sidebar */
    .sidebar {
      height: 100%;
      width: 250px;
      position: fixed;
      top: 0;
      left: 0;
      background-color: #516799;
      padding-top: 20px;
      box-shadow: 2px 0 8px rgba(0,0,0,0.15);
    }

    .sidebar a {
      padding: 12px 20px;
      display: block;
      color: #fff;
      text-decoration: none;
      font-size: 16px;
      transition: background 0.3s;
    }

    .sidebar a:hover {
      background-color: #82b9e0;
    }

    .sidebar hr {
      margin: 15px 0;
      border: 0.5px solid rgba(255,255,255,0.3);
    }     .storage Info hr{margin:10px;}
  </style>

</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
     
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>
<script>
function confirmLogout(){
  const logout = confirm("Are you sure you want to log out?");
  if(logout){
    alert("you have been logged out!");
    return true;
  } else {
    alert("You have not been logged out!");
    return false;
  }
}
  document.getElementById('restartButton').onclick = (e) => {
  e.preventDefault();

  if (confirm("Do you  want to restart the device?")) {
    // Call restart endpoint
    fetch('/restart')
      .then(r => r.text())
      .then(msg => {
        alert(msg); // Show "Restarting RMS/Data Logger..."

        // Wait until device reboots, then go to login page
        setTimeout(() => {
          window.location.href = "/api/login1";
        }, 5000); // 5 sec boot delay (adjust if needed)
      })
      .catch(err => alert("Error: " + err));
  } else {
    alert("Restart cancelled.");
  }
};
</script>

<div class="form-container">
 <h2>Disk Storage</h2>
 <div>
  <label>File Upload:</label><br>
  <input type="file" id="file1"><br>
  <button onclick="uploadFiles()">Upload File</button>
</div>
<table border="1" cellpadding="8" cellspacing="0">
 <thead>
  <tr>
    <th>Filename</th>
    <th>Size (bytes)</th>
    <th>Actions</th>
  </tr>
</thead>
  <tbody id="fileTableBody"></tbody>
</table>
 <script>
      function uploadFiles() {
      const File1 = document.getElementById('file1').files[0];
      const formData = new FormData();
      formData.append("file1", File1);
      fetch("/upload", {
        method: "POST",
        body: formData
      })
      .then(response => response.text())
      .then(result => {
        alert(result);
        loadFileList();
      })
      .catch(error => alert("Upload failed: " + error));
    }
       function loadStorageInfo() {
       fetch("/storage")
       .then(response=>response.json())
       .then(data =>{
       document.getElementById("usedBytes").textContent=(data.used /1024).toFixed(4);
        document.getElementById("freeBytes").textContent=(data.free /1024).toFixed(4);
         document.getElementById("totalBytes").textContent=(data.total/1024).toFixed(4);
       });
       }
      function downloadFile(fileName) {
      const link = document.createElement('a');
      link.href = `/download?file=${encodeURIComponent(fileName)}`;
      link.download = fileName;
      document.body.appendChild(link);
      link.click();
      document.body.removeChild(link);}
    function deleteFile(fileName) {
      if (confirm(`Delete ${fileName}?`)) {
        fetch(`/delete?file=${fileName}`)
          .then(res => res.text())
          .then(msg => {
            alert(msg);
            loadFileList();
          });}}
function loadFileList() {
      fetch("/list")
        .then(response => response.json())
        .then(files => {
          const tableBody = document.getElementById("fileTableBody");
          tableBody.innerHTML = "";
          files.forEach(file => {
            const row = document.createElement("tr");
            const nameCell = document.createElement("td");
            nameCell.textContent = file.name.replace(/^\/+/,'');
            const sizeCell = document.createElement("td");
            sizeCell.textContent = file.size;
            const actionCell = document.createElement("td");
            actionCell.innerHTML = `
              <button class="action-btn view-btn" onclick="downloadFile('${file.name}')">Download</button>
              <button class="action-btn delete-btn" onclick="deleteFile('${file.name}')">Delete</button>
            `;
            row.appendChild(nameCell);
            row.appendChild(sizeCell);
            row.appendChild(actionCell);
            tableBody.appendChild(row);});});}
    window.onload =()=>{
    loadFileList();
   };
  </script>
</form>
</div>
</body>
</html>
)=====";
String generateHTML(String asn, String baudrate, String parity, String stopBit,
                    String databits, int reqCount_1,
                    Request_1 reqs_1[MAX_REQUESTS_2]) {
  String html;
  html.reserve(16000);

  html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>RMS/Data Web Configuration</title>
  <style>
    body{margin:0;font-family:Arial,sans-serif;background:#f4f6fb;color:#333}
    .sidebar{height:100%;width:250px;position:fixed;top:0;left:0;background:#516799;padding-top:20px;box-shadow:2px 0 8px rgba(0,0,0,0.15)}
    .sidebar a{padding:12px 20px;display:block;color:#fff;text-decoration:none;font-size:16px;transition:background 0.3s}
    .sidebar a:hover{background:#82b9e0}
    .content{margin-left:250px;padding:20px}
    h1{text-align:center}
    .card{background:#fff;padding:15px;border-radius:8px;margin-bottom:20px;box-shadow:0 2px 6px rgba(0,0,0,0.1)}
    table{border-collapse:collapse;width:100%;margin:15px 0}
    th,td{border:1px solid #ccc;padding:6px;text-align:center}
    th{background:#516799;color:#fff}
    input,select{width:95%;padding:5px;border:1px solid #ccc;border-radius:4px}
    button{background:#516799;color:#fff;border:none;border-radius:4px;padding:8px 12px;margin:5px;cursor:pointer}
    button:hover{background:#2980b9}
  </style>
</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
    
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>

<script>
document.getElementById('restartButton').onclick = e => {
  e.preventDefault();
  if(confirm('Do you  want to restart the device?'))
    fetch('/restart').then(r=>r.text()).then(m=>{
      alert(m);
      setTimeout(()=>{window.location='/api/login1'},5000);
    }).catch(e=>alert('Error:'+e));
  else alert('Restart cancelled');
};
function confirmLogout(){
  if(confirm('Are you sure you want to log out?')){alert('You have been logged out!');return true;}else{alert('You have not been logged out!');return false;}
}
</script>

<div class="content">
<h1>Inverter Configuration</h1>
<form method="POST" action="/submitINVCONFG">

<div class="card">
<h2>Inverter Serial Number (ASN)</h2>
<input type='text' name='asn' value=')rawliteral" +
         asn + R"rawliteral('>

<h2>Serial Communication Settings</h2>
<table>
<thead><tr><th>Baudrate</th><th>parity</th><th>Stop Bit</th><th>Databits</th></tr></thead>
<tbody><tr>
)rawliteral";

  // Baudrate select
  html += "<td><select name='baudrate'>";
  String brs[7] = {"2400", "4800", "9600", "19200", "38400", "57600", "115200"};
  for (String b : brs)
    html += "<option value='" + b + "'" + (baudrate == b ? " selected" : "") +
            ">" + b + "</option>";
  html += "</select></td>";

  // parity
  html += "<td><select name='parity'>";
  html += "<option value='1'" + String(parity == "1" ? " selected" : "") +
          ">None</option>";
  html += "<option value='2'" + String(parity == "2" ? " selected" : "") +
          ">Even</option>";
  html += "<option value='3'" + String(parity == "3" ? " selected" : "") +
          ">Odd</option>";
  html += "</select></td>";

  // Stop bit
  html += "<td><select name='stopBit'>";
  for (int s = 1; s <= 2; s++)
    html += "<option value='" + String(s) + "'" +
            (stopBit == String(s) ? " selected" : "") + ">" + String(s) +
            "</option>";
  html += "</select></td>";

  // Data bits
  html += "<td><select name='databits'>";
  for (int d = 5; d <= 8; d++)
    html += "<option value='" + String(d) + "'" +
            (databits == String(d) ? " selected" : "") + ">" + String(d) +
            "</option>";
  html += "</select></td></tr></tbody></table></div>";

  // Request Configuration
  html += "<div class='card'><h2>Request "
          "Configuration</h2><table><thead><tr><th>Req ID</th><th>Slave "
          "ID</th><th>Start "
          "Addr</th><th>Length</th><th>Function</th></tr></thead><tbody "
          "id='reqBody'>";
  for (int i = 0; i < reqCount_1; i++) {
    html += "<tr><td>" + String(reqs_1[i].requestID_1) + "</td>";
    html += "<td><input name='slaveID_1" + String(reqs_1[i].requestID_1) +
            "' value='" + String(reqs_1[i].slaveID_1) + "'></td>";
    html += "<td><input name='startAddr_1" + String(reqs_1[i].requestID_1) +
            "' value='" + String(reqs_1[i].startAddr_1) + "'></td>";
    html += "<td><input name='length_1" + String(reqs_1[i].requestID_1) +
            "' value='" + String(reqs_1[i].length_1) + "'></td>";
    html +=
        "<td><select name='funcType_1" + String(reqs_1[i].requestID_1) + "'>";
    for (int f = 1; f <= 4; f++)
      html += "<option value='" + String(f) + "'" +
              (reqs_1[i].functionType_1 == f ? " selected" : "") + ">0" +
              String(f) + "</option>";
    html += "</select></td></tr>";
  }
  html += "</tbody></table>";
  html += "<input type='hidden' id='reqCount_1' name='reqCount_1' value='" +
          String(reqCount_1) + "'>";
  html += "<button type='button' onclick='addRow()'>Add</button><button "
          "type='button' onclick='deleteLastreq()'>Delete Last</button><button "
          "type='button' onclick='deleteAllreq()'>Delete All</button></div>";

  html += R"rawliteral(
<script>
let requestId_1 = )rawliteral" +
          String(reqCount_1 + 1) + R"rawliteral(;

function addRow(){
  if(requestId_1>5){ alert('Max 5'); return; }
  let t=document.getElementById('reqBody'), r=document.createElement('tr');
  r.innerHTML=`<td>${requestId_1}</td><td><input name='slaveID_1${requestId_1}'></td><td><input name='startAddr_1${requestId_1}'></td><td><input name='length_1${requestId_1}'></td><td><select name='funcType_1${requestId_1}'><option value='1'>01</option><option value='2'>02</option><option value='3'>03</option><option value='4'>04</option></select></td>`;
  t.appendChild(r); requestId_1++;
  document.getElementById('reqCount_1').value = requestId_1-1;
}
function deleteLastreq(){
  let t=document.getElementById('reqBody');
  if(t.rows.length>0){
    t.deleteRow(t.rows.length-1);
    requestId_1--;
    document.getElementById('reqCount_1').value=requestId_1-1;
  }
}
function deleteAllreq(){
  let t=document.getElementById('reqBody');
  while(t.rows.length>0) t.deleteRow(0);
  requestId_1=1;
  document.getElementById('reqCount_1').value=0;
}
</script>

<div class="card"><button type='submit'>Submit</button></div>
</form></div></body></html>
)rawliteral";

  return html;
}

String generateUUIDHTML(int uuidCount_1, UUIDTag_1 uuidList_1[MAX_UUIDS_2],
                        int uuidCount_2, UUIDTag_1 uuidList_2[MAX_UUIDS_2],
                        int uuidCount_3, UUIDTag_1 uuidList_3[MAX_UUIDS_2],
                        int uuidCount_4, UUIDTag_1 uuidList_4[MAX_UUIDS_2]) {
  String html;
  html.reserve(20000);

  html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>RMS/Data Web Configuration</title>
  <style>
    body{margin:0;font-family:Arial,sans-serif;background:#f4f6fb;color:#333}
    .sidebar{height:100%;width:250px;position:fixed;top:0;left:0;background:#516799;padding-top:20px;box-shadow:2px 0 8px rgba(0,0,0,0.15)}
    .sidebar a{padding:12px 20px;display:block;color:#fff;text-decoration:none;font-size:16px;transition:background 0.3s}
    .sidebar a:hover{background:#82b9e0}
    .content{margin-left:250px;padding:20px}
    h1{text-align:center}
    .card{background:#fff;padding:15px;border-radius:8px;margin-bottom:20px;box-shadow:0 2px 6px rgba(0,0,0,0.1)}
    table{border-collapse:collapse;width:100%;margin:15px 0}
    th,td{border:1px solid #ccc;padding:6px;text-align:center}
    th{background:#3498db;color:#fff}
    input,select{width:95%;padding:5px;border:1px solid #ccc;border-radius:4px}
    button{background:#3498db;color:#fff;border:none;border-radius:4px;padding:8px 12px;margin:5px;cursor:pointer}
    button:hover{background:#2980b9}
  </style>
</head>
<body>
 <div class="sidebar">
     <a href="/SysInfo">System Information</a>
    
    
    
     
    
    <a href="#" id="restartButton">Reboot Gateway</a>
    <a href="/STNFO">Disk Storage</a>
    <a href="/Logout" onclick = "return confirmLogout();">Logout</a>
  </div>

<div class="content">
<h1>UUID Configuration</h1>
<form method="POST" action="/submitUUIDSUB">

<div class='card'>
  <h2>Select UUID Configuration</h2>
  <select id='tableSelect' onchange='loadUUIDTable(this.value)'>
    <option value='1' selected>Single Phase</option>
    <option value='2'>Three Phase</option>
  </select>
</div>

<div class="card" id="uuidTableContainer"></div>

<input type="hidden" id="selectedTable" name="selectedTable" value="1">
<input type="hidden" id="uuidCount_1" name="uuidCount_1" value="0">
<input type="hidden" id="uuidCount_2" name="uuidCount_2" value="0">
<input type="hidden" id="uuidCount_3" name="uuidCount_3" value="0">
<input type="hidden" id="uuidCount_4" name="uuidCount_4" value="0">

<div class="card">
  <button type="submit">Submit</button>
</div>

</form>
</div>

<script>
document.getElementById('restartButton').onclick = e => {
  e.preventDefault();
  if(confirm('Do you want to restart the device?')){
    fetch('/restart').then(r=>r.text()).then(m=>{
      alert(m);
      setTimeout(()=>{window.location='/api/login1'},5000);
    });
  }
};

function confirmLogout(){
  return confirm('Are you sure you want to log out?');
}

let uuidID_1 = )rawliteral" +
         String(uuidCount_1 + 1) + R"rawliteral(;
let uuidID_2 = )rawliteral" +
         String(uuidCount_2 + 1) + R"rawliteral(;
let uuidID_3 = )rawliteral" +
         String(uuidCount_3 + 1) + R"rawliteral(;
let uuidID_4 = )rawliteral" +
         String(uuidCount_4 + 1) + R"rawliteral(;

function loadUUIDTable(id){
  document.getElementById('uuidTableContainer').innerHTML = "";
  document.getElementById('selectedTable').value = id;
  fetch('/api/config/parameter?table=' + id)
    .then(r => r.text())
    .then(html => document.getElementById('uuidTableContainer').innerHTML = html);
}

function addUUID(){
  const table = document.getElementById('selectedTable').value;
  let tbody = document.getElementById('uuidBody');
  if(!tbody) return;

  let id, prefix;
  if(table==='1'){id=uuidID_1;prefix='1';}
  else if(table==='2'){id=uuidID_2;prefix='2';}
  else if(table==='3'){id=uuidID_3;prefix='3';}
  else {id=uuidID_4;prefix='4';}

  if(id > 60){ alert('Max 60 UUIDs allowed'); return; }

  let row=document.createElement('tr');
  row.innerHTML=`
    <td>${id}</td>
    <td><input name="parameterName_${prefix}${id}"></td>
    <td><input name="tagName_${prefix}${id}"></td>
    <td><input name="requestID_${prefix}${id}"></td>
    <td>
      <select name="dataType_${prefix}${id}">
        <option value="0">Unsigned Integer</option>
        <option value="1">Signed Integer</option>
        <option value="2">Long</option>
        <option value="3">Long Inverse</option>
        <option value="4">Float</option>
        <option value="5">Float Inverse</option>
        <option value="6">Double</option>
        <option value="7">Double Inverse</option>
      </select>
    </td>
    <td><input name="reg_${prefix}${id}"></td>
    <td><input name="mf_${prefix}${id}"></td>
    <td><input name="vd_${prefix}${id}"></td>
    <td><input name="alarm_${prefix}${id}"></td>
    <td><input name="alarm_h_${prefix}${id}"></td>
    <td><input name="alarm_l_${prefix}${id}"></td>
  `;
  tbody.appendChild(row);

  if(table==='1'){uuidID_1++;document.getElementById('uuidCount_1').value=uuidID_1-1;}
  else if(table==='2'){uuidID_2++;document.getElementById('uuidCount_2').value=uuidID_2-1;}
  else if(table==='3'){uuidID_3++;document.getElementById('uuidCount_3').value=uuidID_3-1;}
  else{uuidID_4++;document.getElementById('uuidCount_4').value=uuidID_4-1;}
}

function deleteLastUUID(){
  let tbody=document.getElementById('uuidBody');
  if(!tbody||tbody.rows.length===0) return;
  tbody.deleteRow(tbody.rows.length-1);

  const t=document.getElementById('selectedTable').value;
  if(t==='1'&&uuidID_1>1){uuidID_1--;document.getElementById('uuidCount_1').value=uuidID_1-1;}
  else if(t==='2'&&uuidID_2>1){uuidID_2--;document.getElementById('uuidCount_2').value=uuidID_2-1;}
  else if(t==='3'&&uuidID_3>1){uuidID_3--;document.getElementById('uuidCount_3').value=uuidID_3-1;}
  else if(t==='4'&&uuidID_4>1){uuidID_4--;document.getElementById('uuidCount_4').value=uuidID_4-1;}
}

function deleteAllUUIDs(){
  let tbody=document.getElementById('uuidBody');
  if(!tbody) return;
  while(tbody.rows.length>0) tbody.deleteRow(0);

  uuidID_1=uuidID_2=uuidID_3=uuidID_4=1;
  document.getElementById('uuidCount_1').value=0;
  document.getElementById('uuidCount_2').value=0;
  document.getElementById('uuidCount_3').value=0;
  document.getElementById('uuidCount_4').value=0;
}

window.addEventListener('load',()=>loadUUIDTable('1'));
</script>

</body>
</html>
)rawliteral";

  return html;
}
bool isValidSSID(String ssid) {
  if (ssid.length() != 7)
    return false;
  if (!ssid.startsWith("RMS-"))
    return false;

  for (int i = 3; i < 7; i++) {
    if (!isAlphaNumeric(ssid[i]))
      return false;
  }

  return true;
}

void handleCredential() {
  if (getFloatValue(SECURITY_CHECK) == 2) {

    setFloatValue(LAST_QUERY, rtcSeconds);
    if (!authenticateRequest())
      return;

    if (config_server.method() == HTTP_GET) {

      ssid = wifi_ssid;
      pass = wifi_password;
      device_username = wifi_ssid;
      mqttpass1 = device_password;

      wifi_ssid = cfg.text_read(17);
      wifi_password = cfg.text_read(18);
      device_username = wifi_defaultname;
      device_password = cfg.text_read(33);
      delay(10);

      String json = "{";
      json += "\"Flag\":true,";
      json += "\"Message\":\"success\",";
      json += "\"Data\":{";
      json += "\"wifi_ssid\":\"" + ssid + "\",";
      json += "\"wifi_password\":\"" + pass + "\",";
      json += "\"device_username\":\"" + wifi_defaultname + "\",";
      json += "\"device_password\":\"" + mqttpass1 + "\"";
      json += "}}";
      config_server.send(200, "application/json", json);
      return;
    }

    if (config_server.method() == HTTP_POST) {
      String body = config_server.arg("plain");
      StaticJsonBuffer<512> jsonBuffer;
      JsonObject &root = jsonBuffer.parseObject(body);

      if (!root.success()) {
        // Serial.println("JSON parse failed!");
        config_server.send(
            400, "application/json",
            "{\"Flag\":false,\"Message\":\"INVALID_JSON\",\"Data\":null}");
        return;
      }
      // if (!root.containsKey("wifi_ssid") ||
      // !root.containsKey("device_password") ||
      // !root.containsKey("wifi_password"))
      // {
      if (!root.containsKey("wifi_ssid") ||
          !root.containsKey("wifi_password")) {
        config_server.send(400, "application/json",
                           "{\"Flag\":false,\"Message\":\"Required parameters "
                           "not provided\",\"Data\":null}");
        return;
      }
      wifi_ssid = root["wifi_ssid"] | "";
      wifi_password = root["wifi_password"] | "";
      device_password = root["device_password"] | "";

      if (wifi_ssid.length() == 0 || device_password.length() == 0 ||
          wifi_password.length() == 0) {
        config_server.send(422, "application/json",
                           "{\"Flag\":false,\"Message\":\"Invalid format or "
                           "value\",\"Data\":null}");

        return;
      }
      if (!isValidSSID(wifi_ssid)) {
        config_server.send(
            422, "application/json",
            "{\"Flag\":false,\"Message\":\"SSID must be in format "
            "RMS-XXXX\",\"Data\":null}");

        return;
      }

      if (wifi_password.length() < 5 || wifi_password.length() > 12) {
        config_server.send(422, "application/json",
                           "{\"Flag\":false,\"Message\":\"SSID or password "
                           "invalid\",\"Data\":null}");

        return;
      }
      if (device_password.length() < 5 || device_password.length() > 12) {
        config_server.send(422, "application/json",
                           "{\"Flag\":false,\"Message\":\"login password "
                           "invalid\",\"Data\":null}");

        return;
      }

      ssid = wifi_ssid;
      pass = wifi_password;
      wifi_defaultname = device_username;
      mqttpass1 = device_password;

      cfg.text_store(17, wifi_ssid);
      cfg.text_store(18, wifi_password);
      cfg.text_store(33, device_password);
      savedatatoflash();

      if (!cfg.text_store(17, wifi_ssid) ||
          !cfg.text_store(18, wifi_password) ||
          !cfg.text_store(33, device_password)) {
        config_server.send(500, "application/json",
                           "{\"Flag\":false,\"Message\":\"Failed to save "
                           "Configuration\",\"Data\":null}");
        return;
      }

      config_server.send(
          200, "application/json",
          "{\"Flag\":true,\"Message\":\"success\",\"Data\":{\"info\" : "
          "\"Configuration updated successfully. Device restart\"}}");

      delay(1000);
      ESP.restart();
      return;
    }
  } else {
    sendUnauthorized();
  }
}

void handleINVCONFG() {
  if (getFloatValue(SECURITY_CHECK) == 3) {

    setFloatValue(LAST_QUERY, rtcSeconds);

    // Token must exist and must be valid
    if (!authenticateRequest())
      return;

    if (config_server.method() == HTTP_POST) {

      // Raw body check
      if (!config_server.hasArg("plain")) {
        config_server.send(
            400, "application/json",
            "{\"Flag\":false,\"Message\":\"FAIL\",\"Data\":null}");
        return;
      }
      DynamicJsonBuffer jsonBuffer;
      JsonObject &root = jsonBuffer.parseObject(config_server.arg("plain"));

      if (!root.success()) {
        config_server.send(
            400, "application/json",
            "{\"Flag\":false,\"Message\":\"FAIL\",\"Data\":null}");
        return;
      }
      if (!root.containsKey("asn") || !root.containsKey("baudrate") ||
          !root.containsKey("parity") || !root.containsKey("stopBit") ||
          !root.containsKey("databits") || !root.containsKey("reqCount_1")) {

        config_server.send(
            400, "application/json",
            "{\"Flag\":false,\"Message\":\"FAIL\",\"Data\":null}");
        return;
      }
      // Read values
      asn = root["asn"].as<String>();
      baudrate = root["baudrate"].as<String>();
      parity = root["parity"].as<String>();
      stopBit = root["stopBit"].as<String>();
      databits = root["databits"].as<String>();

      // Store ASN
      cfg.text_store(1, asn);
      EEPROM.commit();

      deviceCount_1 = root["devCount_1"];
      if (deviceCount_1 > 0) {
        // Read Modbus requests
        for (int i = 0; i < deviceCount_1 && i < max_device_count; i++) {
          String idx = String(i + 1);

          // if (!root.containsKey("devID_1" + idx) ||
          // !root.containsKey("devslaveId_1" + idx) ||
          // !root.containsKey("devbusId_1" + idx)
          //  || !root.containsKey("devactive_1" + idx) ||
          //  !root.containsKey("devprotocol_1" + idx) ||
          //  !root.containsKey("devport_1" + idx) ||!root.containsKey("devIP_1"
          //  + idx) )
          // {

          //   config_server.send(400, "application/json",
          //                      "{\"Flag\":false,\"Message\":\"FAIL\",\"Data\":null}");
          //   return;
          // }

          devices1[i].id = i + 1;
          devices1[i].slaveId = root["devslaveId_1" + idx].as<int>();
          devices1[i].busId = root["devbusId_1" + idx].as<int>();

          devices1[i].active = root["devactive_1" + idx].as<int>();

          devices1[i].protocol = root["devprotocol_1" + idx].as<int>();

          devices1[i].port = root["devport_1" + idx].as<int>();

          String key = "devIP_1" + String(idx);

          // Serial.println("devices:" + String(devices1[i].slaveId));
          // Serial.println("devices:" + String(devices1[i].busId));
          // Serial.println("devices:" + String(devices1[i].active));
          // Serial.println("devices:" + String(devices1[i].protocol));

          devices1[i].ip = ipaddr_addr(root[key].as<const char *>());
          // Serial.println("devices:" + String(devices1[i].toString()));
        }
      } else {
        deviceCount_1 = 1;
        // addDev(1, 2, 1, 1, String("0"), 502, 1);
        devices1[0].id = 1;
        devices1[0].slaveId = 1;
        devices1[0].busId = 2;
        devices1[0].active = 1;
        devices1[0].protocol = 1;
        devices1[0].port = 502;

        devices1[0].ip = 0;
      }
      requestCount_1 = root["reqCount_1"];

      // Read Modbus requests
      for (int i = 0; i < requestCount_1 && i < MAX_REQUESTS_2; i++) {
        String idx = String(i + 1);

        if (!root.containsKey("slaveID_1" + idx) ||
            !root.containsKey("startAddr_1" + idx) ||
            !root.containsKey("length_1" + idx) ||
            !root.containsKey("funcType_1" + idx)) {

          config_server.send(
              400, "application/json",
              "{\"Flag\":false,\"Message\":\"FAIL\",\"Data\":null}");
          return;
        }

        requests_1[i].requestID_1 = i + 1;
        requests_1[i].slaveID_1 = root["slaveID_1" + idx];

        if (!root.containsKey("busID_1" + idx)) {
          requests_1[i].busId = 2;
        } else {
          requests_1[i].busId = root["busID_1" + idx];
        }
        requests_1[i].startAddr_1 = root["startAddr_1" + idx];
        requests_1[i].length_1 = root["length_1" + idx];
        requests_1[i].functionType_1 = root["funcType_1" + idx];
        // Serial.println("@6017:" + String(requests_1[i].busId) );
      }

      // for (int i = 0; i < requestCount_1; i++)
      // {
      //   debug_info3("postman application data:\t" + String(i) + ":\t" +
      //   String(requests[i].toString()));
      // }

      unmount();
      delay(100);
      if (getFloatValue(WINDBOND_DETECTED) == 1) {
        if (!mount("storage")) {
          unmount();
          delay(100);
          mount("storage");
        }
      } else {
        if (!mount("core")) {
          unmount();
          delay(100);
          mount("core");
        }
      }
      setFloatValue(NET_SETBIT, 1);

      config_server.send(
          200, "application/json",
          "{\"Flag\":true,\"Message\":\"success\",\"Data\":null}");
    }
    if (config_server.method() == HTTP_GET) {

      setFloatValue(LAST_QUERY, rtcSeconds);
      asn = cfg.text_read(1);
      String json = "{";

      json += "\"Flag\":true,";
      json += "\"Message\":\"success\",";
      json += "\"Data\":{";
      json += "\"asn\":\"" + asn + "\",";
      json += "\"baudrate\":" + baudrate + ",";
      json += "\"parity\":" + parity + ",";
      json += "\"stopBit\":" + stopBit + ",";
      json += "\"databits\":" + databits + ",";
      json += "\"reqCount_1\":" + String(requestCount_1);

      for (int i = 0; i < MAX_REQUESTS_2; i++) {
        int idx = i + 1;

        json += ",\"slaveID_1" + String(idx) +
                "\":" + String(requests_1[i].slaveID_1);
        json += ",\"startAddr_1" + String(idx) +
                "\":" + String(requests_1[i].startAddr_1);
        json += ",\"length_1" + String(idx) +
                "\":" + String(requests_1[i].length_1);
        json += ",\"funcType_1" + String(idx) +
                "\":" + String(requests_1[i].functionType_1);
      }

      json += "}}";
      config_server.send(200, "application/json", json);
    }
  } else {
    sendUnauthorized();
  }
}
String extractString(String src, String key) {
  int keyIndex = src.indexOf("\"" + key + "\"");
  if (keyIndex == -1)
    return "";

  int colonIndex = src.indexOf(":", keyIndex);
  if (colonIndex == -1)
    return "";

  int startQuote = src.indexOf("\"", colonIndex + 1);
  if (startQuote == -1)
    return "";

  int endQuote = src.indexOf("\"", startQuote + 1);
  if (endQuote == -1)
    return "";

  return src.substring(startQuote + 1, endQuote);
}

int extractInt(String src, String key) {
  int index = src.indexOf("\"" + key + "\":");
  if (index == -1)
    return 0;

  int start = index + key.length() + 3;
  int end = src.indexOf(",", start);
  if (end == -1)
    end = src.indexOf("}", start);

  return src.substring(start, end).toInt();
}

float extractFloat(String src, String key) {
  int index = src.indexOf("\"" + key + "\":");
  if (index == -1)
    return 0;

  int start = index + key.length() + 3;
  int end = src.indexOf(",", start);
  if (end == -1)
    end = src.indexOf("}", start);

  return src.substring(start, end).toFloat();
}
void handleParametersAPI() {
  // Token must exist and must be valid
  if (getFloatValue(SECURITY_CHECK) == 1) {
    if (!authenticateRequest())
      return;
  }
  if ((getFloatValue(SECURITY_CHECK) == 2) ||
      (getFloatValue(SECURITY_CHECK) == 3) ||
      (getFloatValue(SECURITY_CHECK) == 4) ||
      (getFloatValue(SECURITY_CHECK) == 5)) {
    if (!isAuthenticated()) {
      // Serial.println("is not authenticated....");
      config_server.send(
          401, "application/json",
          "{\"Flag\":false,\"Message\":\"UNAUTHORIZED\",\"Data\":null}");
      isLoggedIn = false;
      setFloatValue(SECURITY_CHECK, 0);
      return;
    }
  }
  if (config_server.method() == HTTP_GET) {
    setFloatValue(LAST_QUERY, rtcSeconds);

    int table =
        config_server.hasArg("table") ? config_server.arg("table").toInt() : 1;

    UUIDTag_1 *list = nullptr;
    uint8_t count = 0;

    if (table == 1) {
      // list = uuids_1;
      // count = uuidCount_1;
    } else if (table == 2) {
      // list = uuids_2;
      // count = uuidCount_2;
    } else if (table == 3) {
      // list = uuids_3;
      // count = uuidCount_3;
    } else if (table == 4) {
      // list = uuids_4;
      // count = uuidCount_4;
    } else {
      config_server.send(
          400, "application/json",
          "{\"status\":\"error\",\"message\":\"Invalid table\"}");
      return;
    }

    // ---- Calculate vdinterval ----
    int vdinterval = 0;

    vdinterval = getFloatValue(VD1_INTERVAL);
    // ---- Build JSON manually ----
    String response = "";
    response.reserve(4096);

    response += "{";
    response += "\"status\":\"success\",";
    response += "\"vdinterval\":" + String(vdinterval) + ",";
    response += "\"table\":" + String(table) + ",";
    response += "\"parameters\":[";
    // Serial.println("response:" + String(response));
    for (int i = 1; i < uuid::uuid_count - 1; i++) {
      // Serial.println("response:" +String(i)  + ":" + String(response));
      response += "{";

      response += "\"id\":\"" + String(tags[i].id) + "\",";
      response += "\"tagName\":\"" + String(tags[i].tagName) + "\",";
      response += "\"requestID\":" + String(tags[i].busId) + ",";
      response += "\"dataType\":" + String(tags[i].dataType) + ",";
      response += "\"reg\":" + String(tags[i].startAddress) + ",";
      response += "\"mf\":" + String(tags[i].mf) + ",";
      response += "\"vd\":" + String(tags[i].virtualDevice) + ",";
      response += "\"add\":" + String(tags[i].valueRegister) + ",";

      // 🔥 Convert uint8_t to "true"/"false"

      response += "\"Alarm\":\"";
      response += (tags[i].alarm == 1 ? "true" : "false");
      response += "\",";

      response += "\"High\":" + String(tags[i].alarm_h) + ",";
      response += "\"Low\":" + String(tags[i].alarm_l);

      response += "}";

      if (i < uuid::uuid_count - 2)
        response += ",";
    }

    response += "]";
    response += "}";

    config_server.send(200, "application/json", response);
  }

  if (config_server.method() == HTTP_POST) {
    // Serial.println("in api call");

    if (getFloatValue(SECURITY_CHECK) == 3) {

      String body = config_server.arg("plain");

      int tableIndex = body.indexOf("\"table\":");

      if (tableIndex == -1) {
        config_server.send(400, "application/json",
                           "{\"Flag\":false,\"Message\":\"Invalid table\"}");
        return;
      }

      int table = body.substring(tableIndex + 8).toInt();

      // debug_info3("Table Received: " + String(table));

      UUIDTag_1 *list = NULL;
      uint8_t *count = NULL;

      if (table == 1) {
        setFloatValue(PHASE_1, 1);
        list = uuids_1;
        count = &uuidCount_1;
      } else if (table == 2) {
        setFloatValue(PHASE_1, 2);
        list = uuids_2;
        count = &uuidCount_2;
      } else if (table == 3) {
        setFloatValue(PHASE_1, 3);
        list = uuids_3;
        count = &uuidCount_3;
      } else if (table == 4) {
        setFloatValue(PHASE_1, 4);
        list = uuids_4;
        count = &uuidCount_4;
      } else {
        config_server.send(400, "application/json",
                           "{\"Flag\":false,\"Message\":\"Invalid table\"}");
        return;
      }

      int start = body.indexOf("[");
      int end = body.lastIndexOf("]");

      if (start == -1 || end == -1) {
        config_server.send(
            400, "application/json",
            "{\"Flag\":false,\"Message\":\"Invalid parameters\"}");
        return;
      }

      String paramsBlock = body.substring(start + 1, end);

      uint8_t count1 = 1;

      while (paramsBlock.length() > 0) {
        int objStart = paramsBlock.indexOf("{");
        int objEnd = paramsBlock.indexOf("}");

        if (objStart == -1 || objEnd == -1)
          break;

        String obj = paramsBlock.substring(objStart, objEnd + 1);

        // list[*count].uuidID_1 = *count + 1;
        // list[*count].tagName_1 = ;

        // list[*count].reg_1 = extractInt(obj, "reg");
        // list[*count].mf_1 = extractFloat(obj, "mf");
        // list[*count].vd_1 = extractInt(obj, "vd");

        String alarmStr = extractString(obj, "Alarm");
        uint8_t alarm = 0;
        if (alarmStr == "true")
          alarm = 1;
        uint16_t valureg = extractInt(obj, "add");
        if (valureg == 0) {
          valureg = 1 + ((count1 - 1) * 2);
        }
        int vd = extractInt(obj, "vd");
        if (vd <= 0)
          vd = 5;
        // uint8_t vd = extractInt(obj, "vd");
        // if (valureg == 0)
        // {
        //   valureg = 1 + ((count1 - 1) * 2);
        // }
        // list[*count].alarm_h_1 = extractFloat(obj, "High");
        // list[*count].alarm_l_1 = extractFloat(obj, "Low");

        // void addTag(uint16_t id, uint8_t busId, uint8_t slaveid, uint8_t
        // dataType, uint16_t addr,
        //             double mf, uint8_t mod, uint8_t vd,
        //             uint8_t fx_code, uint16_t regtype,
        //             float changePer, uint8_t rw, uint16_t valueRegister,
        //             uint16_t storageRegister, String tagName, uint8_t alarm,
        //             float alarm_h, float alarm_l)
        addTag(count1, extractInt(obj, "requestID"), 1,
               extractInt(obj, "dataType"), extractInt(obj, "reg"),
               extractFloat(obj, "mf"), 0, vd, 0, 15, 1, 0, valureg, 0,
               extractString(obj, "tagName"), alarm, extractFloat(obj, "High"),
               extractFloat(obj, "Low"));
        // Serial.print(count1);
        count1++;

        paramsBlock = paramsBlock.substring(objEnd + 1);
      }
      uuid::uuid_count = count1 - 1;
      // Serial.println("count1:" + String(count1));
      savedatatoflash();

      setFloatValue(NET_SETBIT, 3);

      config_server.send(200, "application/json",
                         "{\"Flag\":true,\"Message\":\"success\"}");
    } else {
      sendUnauthorized();
    }
  }
}
void handleHistory() {
  setFloatValue(LAST_QUERY, rtcSeconds);

  // Token must exist and must be valid
  if (!authenticateRequest())
    return;

  // ---- Parameter validation ----
  if (!config_server.hasArg("day") || !config_server.hasArg("vd") ||
      !config_server.hasArg("offset") || !config_server.hasArg("limit")) {
    config_server.send(400, "application/json",
                       "{\"FLAG\":false,\"Message\":\"Missing Parameters\"}");
    return;
  }
  // Serial.println("in handle history");
  String day = config_server.arg("day");
  int vd = config_server.arg("vd").toInt();
  int offset = config_server.arg("offset").toInt();

  int userLimit = config_server.arg("limit").toInt();
  if (userLimit > 96) {
    userLimit = 96;
  }

  if (offset < 0) {
    offset = 0;
  }

  int deviceLimit = 10;

  int limit = userLimit;
  if (limit > deviceLimit) {
    limit = deviceLimit;
  }

  String shortDate =
      day.substring(2, 4) + day.substring(5, 7) + day.substring(8, 10);
  // Serial.println("shortDate: " + String(shortDate));
  setFloatValue(HIST_DATE, (unsigned long)shortDate.toInt());
  setFloatValue(HIST_VD, (unsigned long)vd);
  setFloatValue(HIST_INDEX, (unsigned long)offset);
  setFloatValue(HIST_LIMIT, (unsigned long)limit);

  // dataread = 1;

  setFloatValue(HIST_LOAD, 1);
  while (getFloatValue(HIST_LOAD) == 1) {
    // Serial.println("dataread is 1");
    delay(100);
  }
  // Serial.println("date read done: " + String(getFloatValue(HIST_LOAD)));
  // char filePath[40];
  // sprintf(filePath, "/vd/%s%02d.csv", shortDate.c_str(), vd);
  // debug_info3("in handle history " + String(filePath));
  // if (!mount("storage"))
  // {
  //   unmount();
  //   delay(100);
  //   mount("storage");
  // }
  // if (!Spiffs.exists(filePath)) // -1
  // {
  if (getFloatValue(HIST_LOAD) == -1) {
    config_server.send(200, "application/json",
                       "{\"FLAG\":true,\"Message\":\"Success\",\"Data\":{"
                       "\"returned\":0,\"isLastData\":true,\"data\":[]}}");
    return;
  }
  if (getFloatValue(HIST_LOAD) == -2) {
    config_server.send(500, "application/json",
                       "{\"FLAG\":false,\"Message\":\"File Open Error\"}");
    return;
  }
  if (getFloatValue(HIST_LOAD) == -3) {
    config_server.send(500, "application/json",
                       "{\"FLAG\":false,\"Message\":\"File Size Error\"}");
    return;
  }
  // Serial.println("inconfig web : hist_Data:" + String(hist_data));
  // File file1 = Spiffs.open(filePath);
  // if (!file1)
  // {
  //   config_server.send(500, "application/json",
  //                      "{\"FLAG\":false,\"Message\":\"File Open Error\"}");
  //   return;
  // }

  // int filesize = file1.size();
  // if (filesize == 0)
  // {
  //   config_server.send(500, "application/json",
  //                      "{\"FLAG\":false,\"Message\":\"File Size Error\"}");
  //   return;
  // }
  String response;
  response.reserve(10240);
  // debug_info3("File found ");

  response += "{\"FLAG\":true,\"Message\":\"Success\",\"Data\":{";

  response += "\"day\":\"";
  response += day;
  response += "\",";

  response += "\"vd\":";
  response += vd;
  response += ",";

  response += "\"offset\":";
  response += offset;
  response += ",";

  response += "\"limit\":";
  response += userLimit;
  response += ",";

  response += "\"data\":[";
  response += hist_data;
  // response.concat("{\"FLAG\":true,\"Message\":\"Success\",\"Data\":{");
  // response.concat("\"day\":\"" + day);
  // response.concat("\",");
  // response.concat("\"vd\":");
  // response.concat(String(vd));
  // response.concat(",");
  // response.concat("\"offset\":");
  // response.concat(String(offset));
  // response.concat(",");
  // response.concat("\"limit\":");
  // response.concat(String(userLimit));
  // response.concat(",");
  // response.concat("\"data\":[");

  int sent = 0;
  bool firstObject = true;

  // debug_info3("size:" + String(file1.size()));
  // unsigned char buffer[1024] = {0};
  // String line = "";
  // line.reserve(1024);
  // while (file1.available())
  // {
  //   int len = file1.read(buffer, sizeof(buffer));

  //   debug_info3("line:" + String(len));
  //   // debug_info3("position:" + String(file.position()));
  //   if (!file1)
  //   {
  //     debug_info3("not file breaking");
  //     break;
  //   }

  //   if (len > 0)
  //   {
  //     for (int ih = 0; ih < len; ih++)
  //     {
  //       char c = buffer[ih];

  //       if (c == '\n')
  //       {
  //         // line = line + ",";
  //         // debug_info3("line:" + String(line) + ":currentline:" +
  //         String(currentLine));
  //         // line.trim();
  //         // line = "";
  //         //       // if (line.length() == 0)
  //         //       // {
  //         //       //   line = "";
  //         //       //   continue;
  //         //       // }

  //         //       // if (currentLine < offset)
  //         //       // {
  //         currentLine++;
  //         //       //   line = "";
  //         //       //   continue;
  //         //       // }

  //         //       // if (sent >= limit)
  //         //       // {
  //         //       //   ih = len;
  //         //       //   break;
  //         //       // }
  //         //       // if (!firstObject)
  //         //       // {
  //         //       //   response += ",";
  //         //       // }

  //         //       // response += "{";
  //         //       // if (!firstObject)
  //         //       // {
  //         //       //   response.concaSt(",");
  //         //       // }

  //         //       // response.concat("{");

  //         //       int start = 0;
  //         //       bool firstField = true;

  //         //       // while (true)
  //         //       // {

  //         //       //   int comma1 = line.indexOf(',', start);
  //         //       //   if (comma1 == -1)
  //         //       //   {
  //         //       //     break;
  //         //       //   }

  //         //       //   String key = line.substring(start, comma1);
  //         //       //   start = comma1 + 1;

  //         //       //   int comma2 = line.indexOf(',', start);
  //         //       //   String value;

  //         //       //   if (comma2 == -1)
  //         //       //   {
  //         //       //     value = line.substring(start);
  //         //       //     start = line.length();
  //         //       //   }
  //         //       //   else
  //         //       //   {
  //         //       //     value = line.substring(start, comma2);
  //         //       //     start = comma2 + 1;
  //         //       //   }

  //         //       //   key.trim();
  //         //       //   value.trim();
  //         //       //   debug_info3("key:  " + String(key) + ":value:" +
  //         String(value));
  //         //       //   if (!firstField)
  //         //       //   {
  //         //       //     response += ",";
  //         //       //     // response.concat(",");
  //         //       //   }
  //         //       //   response += "\"";
  //         //       //   response += key;
  //         //       //   response += "\":\"";
  //         //       //   response += value;
  //         //       //   response += "\"";

  //         //       //   // response.concat("\"");
  //         //       //   // response.concat(key);
  //         //       //   // response.concat("\":\"");
  //         //       //   // response.concat(value);
  //         //       //   // response.concat("\"");

  //         //       //   firstField = false;

  //         //       //   if (comma2 == -1)
  //         //       //   {
  //         //       //     break;
  //         //       //   }
  //       }
  //       //       response += "}";
  //       //       // response.concat("}");

  //       //       firstObject = false;
  //       //       sent++;
  //       //       currentLine++;

  //       //       line = "";
  //       // }
  //       else
  //       {
  //         // line += c;
  //       }
  //     }
  //   }
  //   else
  //   {
  //     debug_info3("length is 0");
  //     break;
  //   }
  //   debug_info3("line:" + String(line) + ":currentline:" +
  //   String(currentLine)); if (sent >= limit)
  //   {
  //     debug_info3("File size > limit");
  //     // break;
  //   }
  // }
  // file1.close();
  bool isLastData = false;

  if (getFloatValue(HIST_SENT) < limit) {
    isLastData = true;
  } else {
    isLastData = false;
  }

  response += "],\"returned\":";
  response += getFloatValue(HIST_SENT);
  response += ",\"isLastData\":";
  response += (isLastData ? "true" : "false");
  response += "}}";
  // response.concat("],");
  // response.concat("\"returned\":");
  // response.concat(String(sent));
  // response.concat(",");
  // response.concat("\"isLastData\":");
  // response.concat(isLastData ? "true" : "false");
  // response.concat("}}");

  debug_info3("File sent");
  config_server.send(200, "application/json", response);
  response = "";
}
void handleSubmit() {
  asn = config_server.arg("asn");
  baudrate = config_server.arg("baudrate");
  parity = config_server.arg("parity");
  stopBit = config_server.arg("stopBit");
  databits = config_server.arg("databits");

  cfg.text_store(1, asn);
  if (!EEPROM.commit()) {
    setFloatValue(EEPROM_ERR_COUNT, getFloatValue(EEPROM_ERR_COUNT) + 1);
  }

  requestCount_1 = config_server.arg("reqCount_1").toInt();
  for (int i = 0; i < requestCount_1 && i < MAX_REQUESTS_2; i++) {
    requests_1[i].requestID_1 = i + 1;
    requests_1[i].slaveID_1 =
        config_server.arg("slaveID_1" + String(i + 1)).toInt();
    requests_1[i].startAddr_1 =
        config_server.arg("startAddr_1" + String(i + 1)).toInt();
    requests_1[i].length_1 =
        config_server.arg("length_1" + String(i + 1)).toInt();
    requests_1[i].functionType_1 =
        config_server.arg("funcType_1" + String(i + 1)).toInt();
  }

  // Serial.println("=== CONFIG SUBMITTED ===");
  // Serial.printf("ASN:%s Baud:%s parity:%s Stop:%s Data:%s\n", asn.c_str(),
  // baudrate.c_str(), parity.c_str(), stopBit.c_str(), databits.c_str());

  for (int i = 0; i < requestCount_1; i++) {
    // Serial.println("in config Request:\t" + String(i) + ":\t" +
    // String(requests[i].toString()));
  }

  unmount();
  delay(100);
  if (getFloatValue(WINDBOND_DETECTED) == 1) {
    if (!mount("storage")) {
      unmount();
      delay(100);
      mount("storage");
    }
  } else {
    if (!mount("core")) {
      unmount();
      delay(100);
      mount("core");
    }
  }
  setFloatValue(NET_SETBIT, 1);
  config_server.send(200, "text/html",
                     generateHTML(asn, baudrate, parity, stopBit, databits,
                                  requestCount_1, requests_1));
}
void handleSubmit1() {
  // bool uuid1Submitted = config_server.hasArg("uuidCount_1");
  // bool uuid2Submitted = config_server.hasArg("uuidCount_2");

  uint8_t uuidCount_11 = config_server.arg("uuidCount_1").toInt();
  uint8_t uuidCount_21 = config_server.arg("uuidCount_2").toInt();
  if (uuidCount_11 > 0) {
    setFloatValue(PHASE_1, 1);
    uuidCount_1 = uuidCount_11;
    for (int i = 0; i < uuidCount_11 && i < MAX_UUIDS_2; i++) {
      uuids_1[i].uuidID_1 = i + 1;
      // uuids_1[i].parameterName_1 = config_server.arg("parameterName_1" +
      // String(i + 1));
      uuids_1[i].tagName_1 = config_server.arg("tagName_1" + String(i + 1));
      uuids_1[i].requestID_1 =
          config_server.arg("requestID_1" + String(i + 1)).toInt();
      uuids_1[i].dataType_1 =
          config_server.arg("dataType_1" + String(i + 1)).toInt();
      uuids_1[i].reg_1 = config_server.arg("reg_1" + String(i + 1)).toInt();
      uuids_1[i].mf_1 = config_server.arg("mf_1" + String(i + 1)).toInt();
      uuids_1[i].vd_1 = config_server.arg("vd_1" + String(i + 1)).toInt();
    }
  } else if (uuidCount_21 > 0) {
    setFloatValue(PHASE_1, 3);
    uuidCount_2 = uuidCount_21;
    for (int i = 0; i < uuidCount_21 && i < MAX_UUIDS_2; i++) {
      uuids_2[i].uuidID_1 = i + 1;
      // uuids_2[i].parameterName_1 = config_server.arg("parameterName_2" +
      // String(i + 1));
      uuids_2[i].tagName_1 = config_server.arg("tagName_2" + String(i + 1));
      uuids_2[i].requestID_1 =
          config_server.arg("requestID_2" + String(i + 1)).toInt();
      uuids_2[i].dataType_1 =
          config_server.arg("dataType_2" + String(i + 1)).toInt();
      uuids_2[i].reg_1 = config_server.arg("reg_2" + String(i + 1)).toInt();
      uuids_2[i].mf_1 = config_server.arg("mf_2" + String(i + 1)).toInt();
      uuids_2[i].vd_1 = config_server.arg("vd_2" + String(i + 1)).toInt();
    }
  }
  savedatatoflash();
  // Serial.println("In handle submit" + String(uuidCount_1) + ":" +
  // String(uuidCount_2));
  unmount();
  delay(100);
  if (getFloatValue(WINDBOND_DETECTED) == 1) {
    if (!mount("storage")) {
      unmount();
      delay(100);
      mount("storage");
    }
  } else {
    if (!mount("core")) {
      unmount();
      delay(100);
      mount("core");
    }
  }
  setFloatValue(NET_SETBIT, 3);

  // Always regenerate the updated HTML
  config_server.send(200, "text/html",
                     generateUUIDHTML(uuidCount_1, uuids_1, uuidCount_2,
                                      uuids_2, uuidCount_3, uuids_3,
                                      uuidCount_4, uuids_4));
}

void handleGetUUIDTable() {
  setFloatValue(LAST_QUERY, rtcSeconds);
  if (tokenExpiresIn() == 0) {
    config_server.send(
        401, "application/json",
        "{\"Flag\":false,\"Message\":\"TOKEN_EXPIRED\",\"Data\":null}");
    return;
  }

  if (!tokenExpiresIn() == 0) {

    // --- Read table argument ---
    String tableId = config_server.arg("table");
    // Serial.println("Requested table = [" + tableId + "]");

    UUIDTag_1 *list = nullptr;
    int count = 0;

    // --- Select correct table ---
    if (tableId == "1") {
      if (uuidCount_1 == 0) {
        //  Serial.println("Initializing table 1");
        setFloatValue(PHASE_3, 1);
      }
      list = uuids_1;
      count = uuidCount_1;
    } else if (tableId == "2") {
      if (uuidCount_2 == 0) {
        // Serial.println("Initializing table 2");
        setFloatValue(PHASE_3, 2);
      }
      list = uuids_2;
      count = uuidCount_2;
    } else if (tableId == "3") {
      if (uuidCount_3 == 0) {
        // Serial.println("Initializing table 3");
        setFloatValue(PHASE_3, 3);
      }
      list = uuids_3;
      count = uuidCount_3;
    } else if (tableId == "4") {
      if (uuidCount_4 == 0) {
        // Serial.println("Initializing table 4");
        setFloatValue(PHASE_3, 4);
      }
      list = uuids_4;
      count = uuidCount_4;
    } else {
      config_server.send(400, "text/plain",
                         "Invalid or missing table parameter");
      return;
    }

    if (!list || count <= 0) {
      // Serial.println("No UUID data available for table " + tableId);
      config_server.send(200, "text/html", "<p>No UUID data available</p>");
      return;
    }

    // --- Build HTML ---
    String html;
    html.reserve(2000 + count * 400);

    html += "<div class='card'><h2>Parameter Configuration</h2>";
    html += "<table><thead><tr>"
            "<th>ID</th><th>Parameter Name (Unit)</th><th>JSON Keyword</th>"
            "<th>Request ID</th><th>Data Type</th><th>Modbus Address</th>"
            "<th>Multiplying Factor</th><th>Virtual "
            "Device</th><th>Alarm</th><th>High</th><th>Low</th>"
            "</tr></thead><tbody id='uuidBody'>";

    static const char *dtNames[] = {
        "Unsigned Integer", "Signed Integer", "Long",
        "Long Inverse",     "Float",          "Float Inverse",
        "Double",           "Double Inverse"};

    for (int i = 0; i < count; i++) {
      char mf_buf[16];
      dtostrf(list[i].mf_1, 1, 3, mf_buf);
      int idx = i + 1;

      html += "<tr>";
      html += "<td>" + String(idx) + "</td>";
      html += "<td><input name='tagName_" + tableId + String(idx) +
              "' value='" + list[i].tagName_1 + "'></td>";
      html += "<td><input name='requestID_" + tableId + String(idx) +
              "' value='" + String(list[i].requestID_1) + "'></td>";

      html += "<td><select name='dataType_" + tableId + String(idx) + "'>";
      for (int d = 0; d < 8; d++) {
        html += "<option value='" + String(d) + "'";
        if (list[i].dataType_1 == d)
          html += " selected";
        html += ">" + String(dtNames[d]) + "</option>";
      }
      html += "</select></td>";

      html += "<td><input name='reg_" + tableId + String(idx) + "' value='" +
              String(list[i].reg_1) + "'></td>";
      html += "<td><input name='mf_" + tableId + String(idx) + "' value='" +
              String(mf_buf) + "'></td>";
      html += "<td><input name='vd_" + tableId + String(idx) + "' value='" +
              String(list[i].vd_1) + "'></td>";
      html += "<td><input name='alarm_" + tableId + String(idx) + "' value='" +
              String(list[i].alarm_1) + "'></td>";
      html += "<td><input name='alarm_h_" + tableId + String(idx) +
              "' value='" + String(list[i].alarm_h_1) + "'></td>";
      html += "<td><input name='alarm_l_" + tableId + String(idx) +
              "' value='" + String(list[i].alarm_l_1) + "'></td>";
      html += "</tr>";
    }

    html += "</tbody></table>";
    html += "<input type='hidden' id='uuidCount_" + tableId +
            "' name='uuidCount_" + tableId + "' value='" + String(count) + "'>";
    html += "<button type='button' onclick='addUUID()'>Add Parameter</button>";
    html +=
        "<button type='button' onclick='deleteLastUUID()'>Delete Last</button>";
    html += "</div>";

    config_server.send(200, "text/html", html);
  }
}
void handleFileUpload() {
  HTTPUpload &upload = config_server.upload();

  String filename = "/" + upload.filename;
  // String filename = upload.filename;
  if (upload.status == UPLOAD_FILE_START) {

    if ((filename == "/uuid.csv") || (filename == "/req.csv") ||
        (filename == "/dev.csv") || (filename == "/net.csv") ||
        (filename == "/rootCA.pem") || (filename == "/client.pem") ||
        (filename == "/key.pem") || (filename == "/importconfig.csv")) {

      if (!mount("config")) {

        unmount();
        delay(100);
        mount("config");
      }
    } else {

      if (getFloatValue(WINDBOND_DETECTED) == 1) {
        if (!mount("storage")) {
          unmount();
          delay(100);
          mount("storage");
        }
      } else {
        if (!mount("core")) {
          unmount();
          delay(100);
          mount("core");
        }
      }
    }

    uploadFile = Spiffs.open(filename, "w");
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (uploadFile)
      uploadFile.write(upload.buf, upload.currentSize);
  } else if (upload.status == UPLOAD_FILE_END) {
    if (uploadFile) {
      uploadFile.close();
    }
    if ((filename == "/uuid.csv") || (filename == "/req.csv") ||
        (filename == "/dev.csv") || (filename == "/net.csv") ||
        (filename == "/rootCA.pem") || (filename == "/client.pem") ||
        (filename == "/key.pem") || (filename == "/importconfig.csv")) {
      unmount();
      delay(100);
      if (getFloatValue(WINDBOND_DETECTED) == 1) {
        if (!mount("storage")) {
          unmount();
          delay(100);
          mount("storage");
        }
      } else {
        if (!mount("core")) {
          unmount();
          delay(100);
          mount("core");
        }
      }
    }
  }
}
// SSL Mode handler
void handleSubmitSSL() {

  url = config_server.arg("servername_ssl");
  clientStr = config_server.arg("client_id");
  mqttpass = config_server.arg("password");
  mqttuser = config_server.arg("username");

  setFloatValue(IOT_SOLUTION, config_server.arg("solution_type").toInt());
  setFloatValue(PORT, config_server.arg("server_port").toInt());

  cfg.text_store(6, url);
  cfg.text_store(7, clientStr);
  cfg.text_store(8, mqttuser);
  cfg.text_store(9, mqttpass);

  // setFloatValue(CERT, 3);
  savedatatoflash();
  config_server.sendHeader("Location", "/RemoteSerConfig", true);
  config_server.send(303); // 303 See Other - Redirects back to the main page
}

void redirectToLogin() {
  config_server.sendHeader("Location", "/", true);
  config_server.send(303);
}

void handleRoot() {

  isLoggedIn = false;
  config_server.send(200, "text/html", loginpage1);
}
String tokenToString() {
  char buf[6]; // 5 digits + null
  snprintf(buf, sizeof(buf), "%05lu", currentToken);
  return String(buf);
}
void generateToken() {
  currentToken = random(0, 100000);
  tokenCreatedAt = millis();

  // Serial.print("Generated Token: ");
  // Serial.println(tokenToString());
}
unsigned long tokenExpiresIn() {
  unsigned long elapsed = (millis() - tokenCreatedAt) / 1000;
  if (elapsed >= TOKEN_VALID_SECONDS)
    return 0;
  return TOKEN_VALID_SECONDS - elapsed;
}

void handleDownload() {
  if (!config_server.hasArg("file")) {
    config_server.send(400, "text/plain", "File parameter missing");
    return;
  }

  String fileName = config_server.arg("file");

  if (getFloatValue(WINDBOND_DETECTED) == 1) {
    if (!mount("storage")) {
      unmount();
      delay(100);
      mount("storage");
    }
  } else {
    if (!mount("core")) {
      unmount();
      delay(100);
      mount("core");
    }
  }

  File file = SPIFFS.open("/vd/" + fileName, "r");
  // Serial.println("going to mount storage" + String(file) + ":" +
  // String(fileName));
  if (!file) {
    config_server.send(404, "text/plain", "File not found");
    return;
  }
  // Serial.println("@6966");
  config_server.sendHeader("Content-Disposition",
                           "attachment; filename=/vd/" + fileName);

  config_server.streamFile(file, "application/octet-stream");

  file.close();
}
void handleLoginapi() {
  // Serial.println("in loginapi");
  setFloatValue(LAST_QUERY, rtcSeconds);
  if (!config_server.hasArg("username") || !config_server.hasArg("password")) {
    // Serial.println("ARGs not found");
    config_server.send(200, "application/json",
                       "{\"Flag\":false,\"Message\":\"fail\",\"Data\":null}");
    return;
  }

  String user = config_server.arg("username");
  String pass = config_server.arg("password");
  // Serial.println("LOGIN_USER:" + String(LOGIN_USER));
  // Serial.println("LOGIN_PASS:" + String(LOGIN_PASS));
  // Serial.println("user:" + String(user));
  // Serial.println("pass:" + String(pass));

  if (user == LOGIN_USER && pass == LOGIN_PASS) {
    isLoggedIn = true;
    generateToken();

    String json = "{"
                  "\"Flag\":true,"
                  "\"Message\":\"success\","
                  "\"Data\":{"
                  "\"token\":\"" +
                  tokenToString() +
                  "\","
                  "\"valid_for\":" +
                  String(TOKEN_VALID_SECONDS) +
                  "}"
                  "}";

    config_server.send(200, "application/json", json);
  } else {
    isLoggedIn = false;
    config_server.send(200, "application/json",
                       "{\"Flag\":false,\"Message\":\"fail\",\"Data\":null}");
  }
}
void handleLogin() {
  setFloatValue(LAST_QUERY, rtcSeconds);
  String usersname = config_server.arg("usersname");
  String pass = config_server.arg("pass");

  if (usersname == correctUsersname && pass == correctPass) {
    isLoggedIn = true;
    config_server.sendHeader("Location", "/SysInfo", true);
    config_server.send(303);
  } else {
    isLoggedIn = false;
    config_server.send(200, "text/html", loginpage1);
  }
}

void handleSysInfo() {
  setFloatValue(LAST_QUERY, rtcSeconds);
  // if (!isLoggedIn)
  // {
  //   config_server.send(401, "text/html", loginpage1); // redirect to login if
  //   not logged in return;
  // }
  config_server.send(200, "text/html", generateHtmlPage());
}

void handleLogout() {
  isLoggedIn = false;
  redirectToLogin();
}
void handlestatusupadate() {
  String diStatusJson =
      "{\"status\": \"" + String(getFloatValue(CERT_PROCESS_ST)) + "\"}";
  if (getFloatValue(CERT) == 0) {
    setFloatValue(CERT, 1);
  }
  config_server.send(200, "application/json", diStatusJson);
}

void handlestoragecontain() {
  String page = htmlContentfile;
  //  page.replace("%SIDEPANE%", sidepane_html);
  config_server.send(200, "text/html", page);
  page = "";
}

void handleModeSelection() {
  String page = htmlserver;
  page.replace("{SERVERNAME_SSL}", user1);
  page.replace("{SERVER_PORT}", String(getFloatValue(PORT)));
  page.replace("{CLIENT_ID}", clientStr);

  page.replace("{USERNAME}", String(username));
  page.replace("{PASSWORD}", String(password));
  if (getFloatValue(CERT_PROCESS_ST) == 0) {
    page.replace("{S1}", String("-"));
    page.replace("{S2}", String("-"));
    page.replace("{S3}", String("-"));
    page.replace("{S4}", String("-"));
    page.replace("{S5}", String("-"));
    page.replace("{S6}", String("-"));
  } else if (getFloatValue(CERT_PROCESS_ST) == 6) {
    page.replace("{S1}", String("Sucess"));
    page.replace("{S2}", String("Sucess"));
    page.replace("{S3}", String("Sucess"));
    page.replace("{S4}", String("Sucess"));
    page.replace("{S5}", String("Sucess"));
    page.replace("{S6}", String("Sucess"));
  } else {

    page.replace("{S1}", String("-"));
    page.replace("{S2}", String("-"));
    page.replace("{S3}", String("-"));
    page.replace("{S4}", String("-"));
    page.replace("{S5}", String("-"));
    page.replace("{S6}", String("-"));
  }

  // page.replace("{FILE_UPLOAD}", String(getFloatValue(SSL_GSM)) == "2" ?
  // "block" : "none");

  config_server.send(200, "text/html", page);
  page = "";
}
void handleuuid() {
  config_server.send(200, "text/html",
                     generateHTML(asn, baudrate, parity, stopBit, databits,
                                  requestCount_1, requests_1));
}
void handleuuid1() {
  config_server.send(200, "text/html",
                     generateUUIDHTML(uuidCount_1, uuids_1, uuidCount_2,
                                      uuids_2, uuidCount_3, uuids_3,
                                      uuidCount_4, uuids_4));
}
void handleRestart() {
  setFloatValue(LAST_QUERY, rtcSeconds);
  // Get raw JSON body
  if (!authenticateRequest())
    return;

  config_server.send(200, "text/plain", "RMS/Data Logger Restarted..");
  delay(1000);
  ESP.restart();
}
#ifndef EN_DLMS_ACCESS
void handleinvertorstatus() {
  config_server.send(200, "text/html", invertorstatus);
}

void handlefault1() { config_server.send(200, "text/html", invertorFault1); }
void handlefault2() { config_server.send(200, "text/html", invertorFault2); }
void handlefault3() { config_server.send(200, "text/html", invertorFault3); }
void handlefault4() { config_server.send(200, "text/html", invertorFault4); }
void handlefault5() { config_server.send(200, "text/html", invertorFault5); }

// void restart()
// {
//   config_server.send(200, "text/plain", "Restarting ESP... ");
//   delay(1000);
//   ESP.restart();
// }

// void handleSubmitsim()
// {
//   setFloatValue(SIM, config_server.arg("sim").toInt());
//   apn2 = config_server.arg("apnn").c_str();
//   apn1 = config_server.arg("apn").c_str();
//   cfg.text_store(3, apn2);
//   cfg.text_store(0, apn1);
//   savedatatoflash();
//   // storestring(apn12, 7);
//   // storestring(apn11, 2);
//   // savedatatoeeprom();
//   config_server.sendHeader("Location", "/IntSerConfig", true);
//   config_server.send(303); // 303 See Other - Redirects back to the main page
// }

// void handleSubmitsms()
// {
//   String mo11 = String(config_server.arg("number1").charAt(0)) +
//   String(config_server.arg("number1").charAt(1)) +
//   String(config_server.arg("number1").charAt(2)) +
//   String(config_server.arg("number1").charAt(3)) +
//   String(config_server.arg("number1").charAt(4)); String mo12 =
//   String(config_server.arg("number1").charAt(5)) +
//   String(config_server.arg("number1").charAt(6)) +
//   String(config_server.arg("number1").charAt(7)) +
//   String(config_server.arg("number1").charAt(8)) +
//   String(config_server.arg("number1").charAt(9));

//   current_c2 = config_server.arg("limit2").toInt();
//   max_counter = config_server.arg("limits").toInt();

//   setFloatValue(SMS_TIME, config_server.arg("sms_time").toInt());
//   setFloatValue(NUMBER1, mo11.toInt());
//   setFloatValue(NUMBER2, mo12.toInt());

//   strcpy(m1, config_server.arg("message").c_str());
//   // storestring(m1, 4);
//   // savedatatoeeprom();
//   savedatatoflash();
//   config_server.sendHeader("Location", "/sms", true);
//   config_server.send(303);
//   // config_server.send(200, "text/plain", "mobilenumber Saved!");
// }

void handleSubmitsms() {
  current_c2 = config_server.arg("limit2").toInt();
  max_counter = config_server.arg("limits").toInt();

  setFloatValue(SMS_TIME, config_server.arg("sms_time").toInt());

  // first 5 digits
  setFloatValue(NUMBER1, config_server.arg("number1").substring(0, 5).toInt());

  // next 5 digits
  setFloatValue(NUMBER2, config_server.arg("number1").substring(5, 10).toInt());

  strcpy(m1, config_server.arg("message").c_str());

  savedatatoflash();

  config_server.sendHeader("Location", "/sms", true);
  config_server.send(303);
}

// void handlesms()
// {
//   String pag = htmlContent;
//   pag.replace("{MESSAGE}", String(m1));
//   pag.replace("{LIMIT2}", String(getFloatValue(CURRENT_COUNT))); // for di2
//   pag.replace("{LIMITS}", String(max_counter));                  // for max
//   pag.replace("{SMS_TIME}", String(getFloatValue(SMS_TIME)));

//   if (getFloatValue(NUMBER1) > 0 && getFloatValue(NUMBER2) > 0)
//   {
//     pag.replace("{NUMBER1}", String(getFloatValue(NUMBER1)) +
//     String(getFloatValue(NUMBER2)));
//   }
//   else
//   {
//     pag.replace("{NUMBER1}", String(" "));
//   }

//   // pag.replace("%SIDEPANE%", sidepane_html);
//   config_server.send(200, "text/html", pag);
//   pag = "";
// }

String buildInputField(int method, float value) {
  String field;
  if (method == 1) { // Value
    field = "<input type='text' value='" + String((int)value) +
            "' class='inputValue'>";
  } else if (method == 2) { // Bitwise
    field = "<select class='inputValue'>";
    for (int i = 0; i <= 15; i++) {
      field += "<option value='" + String(i) + "'";
      if (i == (int)value)
        field += " selected";
      field += ">" + String(i) + "</option>";
    }
    field += "</select>";
  } else { // Value
    field = "<input type='text' value='" + String((int)value) +
            "' class='inputValue'>";
  }
  return field;
}

String buildInputField2(int method2, float value) {
  String field2;
  if (method2 == 1) { // Value
    field2 =
        "<input type='text' value='" + String((int)value) + "' class='input2'>";
  } else if (method2 == 2) { // Bitwise
    field2 = "<select class='input2'>";
    for (int i = 0; i <= 15; i++) {
      field2 += "<option value='" + String(i) + "'";
      if (i == (int)value)
        field2 += " selected";
      field2 += ">" + String(i) + "</option>";
    }
    field2 += "</select>";
  } else { // Value
    field2 =
        "<input type='text' value='" + String((int)value) + "' class='input2'>";
  }
  return field2;
}
#ifndef EN_DLMS_ACCESS
void handleinvertor_status() {
  String page = invertorstatus;
  int currentReq = (int)getFloatValue(INVERTER_STATUS_REQID);

  page.replace("{reqId_invertorstatus1}", currentReq == 1 ? "selected" : "");
  page.replace("{reqId_invertorstatus2}", currentReq == 2 ? "selected" : "");
  page.replace("{reqId_invertorstatus3}", currentReq == 3 ? "selected" : "");
  page.replace("{reqId_invertorstatus4}", currentReq == 4 ? "selected" : "");
  page.replace("{reqId_invertorstatus5}", currentReq == 5 ? "selected" : "");

  page.replace("{OFF_REG}", String(getFloatValue(OFF_REG_ADD)));
  page.replace("{OFF_INPUT}",
               buildInputField(getFloatValue(OFF_VALUE_BITWISE_CHOOSE),
                               getFloatValue(OFF_VALUE_BITWISE_STORAGE)));
  page.replace("{OFF_REG2}", String(getFloatValue(OFF_REG_ADD_2)));
  page.replace("{OFF_INPUT2}",
               buildInputField2(getFloatValue(OFF_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(OFF_VALUE_BITWISE_STORAGE_2)));
  page.replace("{OFF_VALUE2}", getFloatValue(OFF_VALUE_BITWISE_CHOOSE_2) == 1
                                   ? "selected"
                                   : "");
  page.replace("{OFF_BITWISE2}", getFloatValue(OFF_VALUE_BITWISE_CHOOSE_2) == 2
                                     ? "selected"
                                     : "");
  page.replace("{OFF_VALUE}",
               getFloatValue(OFF_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{OFF_BITWISE}",
               getFloatValue(OFF_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{OFF_AND}",
               getFloatValue(OFF_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{OFF_OR}",
               getFloatValue(OFF_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{OFF_SINGLE}",
               getFloatValue(OFF_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{OFF_EXTRA_STYLE}",
               getFloatValue(OFF_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{ON_REG}", String(getFloatValue(ON_REG_ADD)));
  page.replace("{ON_INPUT}",
               buildInputField(getFloatValue(ON_VALUE_BITWISE_CHOOSE),
                               getFloatValue(ON_VALUE_BITWISE_STORAGE)));
  page.replace("{ON_REG2}", String(getFloatValue(ON_REG_ADD_2)));
  page.replace("{ON_INPUT2}",
               buildInputField2(getFloatValue(ON_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(ON_VALUE_BITWISE_STORAGE_2)));
  page.replace("{ON_VALUE2}",
               getFloatValue(ON_VALUE_BITWISE_CHOOSE_2) == 1 ? "selected" : "");
  page.replace("{ON_BITWISE2}",
               getFloatValue(ON_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected" : "");
  page.replace("{ON_VALUE}",
               getFloatValue(ON_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{ON_BITWISE}",
               getFloatValue(ON_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{ON_AND}",
               getFloatValue(ON_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{ON_OR}",
               getFloatValue(ON_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{ON_SINGLE}",
               getFloatValue(ON_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{ON_EXTRA_STYLE}",
               getFloatValue(ON_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FAULT_REG}", String(getFloatValue(FAULT_REG_ADD)));
  page.replace("{FAULT_INPUT}",
               buildInputField(getFloatValue(FAULT_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FAULT_VALUE_BITWISE_STORAGE)));
  page.replace("{FAULT_REG2}", String(getFloatValue(FAULT_REG_ADD_2)));
  page.replace("{FAULT_INPUT2}",
               buildInputField2(getFloatValue(FAULT_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FAULT_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FAULT_VALUE2}",
               getFloatValue(FAULT_VALUE_BITWISE_CHOOSE_2) == 1 ? "selected"
                                                                : "");
  page.replace("{FAULT_BITWISE2}",
               getFloatValue(FAULT_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                                : "");
  page.replace("{FAULT_VALUE}", getFloatValue(FAULT_VALUE_BITWISE_CHOOSE) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FAULT_BITWISE}", getFloatValue(FAULT_VALUE_BITWISE_CHOOSE) == 2
                                      ? "selected"
                                      : "");
  page.replace("{FAULT_AND}",
               getFloatValue(FAULT_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FAULT_OR}",
               getFloatValue(FAULT_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FAULT_SINGLE}",
               getFloatValue(FAULT_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FAULT_EXTRA_STYLE}",
               getFloatValue(FAULT_INVERTOR_METHOD) == 3 ? "-" : "");

  // OTHERS
  page.replace("{OTHERS_REG}", String(getFloatValue(OTHERS_REG_ADD)));
  page.replace("{OTHERS_INPUT}",
               buildInputField(getFloatValue(OTHERS_VALUE_BITWISE_CHOOSE),
                               getFloatValue(OTHERS_VALUE_BITWISE_STORAGE)));
  page.replace("{OTHERS_REG2}", String(getFloatValue(OTHERS_REG_ADD_2)));
  page.replace("{OTHERS_INPUT2}",
               buildInputField2(getFloatValue(OTHERS_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(OTHERS_VALUE_BITWISE_STORAGE_2)));
  page.replace("{OTHERS_VALUE2}",
               getFloatValue(OTHERS_VALUE_BITWISE_CHOOSE_2) == 1 ? "selected"
                                                                 : "");
  page.replace("{OTHERS_BITWISE2}",
               getFloatValue(OTHERS_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                                 : "");
  page.replace("{OTHERS_VALUE}", getFloatValue(OTHERS_VALUE_BITWISE_CHOOSE) == 1
                                     ? "selected"
                                     : "");
  page.replace("{OTHERS_BITWISE}",
               getFloatValue(OTHERS_VALUE_BITWISE_CHOOSE) == 2 ? "selected"
                                                               : "");
  page.replace("{OTHERS_AND}",
               getFloatValue(OTHERS_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{OTHERS_OR}",
               getFloatValue(OTHERS_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{OTHERS_SINGLE}",
               getFloatValue(OTHERS_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{OTHERS_EXTRA_STYLE}",
               getFloatValue(OTHERS_INVERTOR_METHOD) == 3 ? "-" : "");

  // SWITCH_EN
  page.replace("{SWITCH_EN_REG_1}", String(getFloatValue(SWITCH_EN_REG_ADD)));
  page.replace("{SWITCH_EN_INPUT_1}",
               buildInputField(getFloatValue(SWITCH_EN_VALUE_BITWISE_CHOOSE),
                               getFloatValue(SWITCH_EN_VALUE_BITWISE_STORAGE)));
  page.replace("{SWITCH_EN_VALUE}",
               getFloatValue(SWITCH_EN_VALUE_BITWISE_CHOOSE) == 1 ? "selected"
                                                                  : "");
  page.replace("{SWITCH_EN_BITWISE}",
               getFloatValue(SWITCH_EN_VALUE_BITWISE_CHOOSE) == 2 ? "selected"
                                                                  : "");

  page.replace("{SWITCH_DIS_REG_1}", String(getFloatValue(SWITCH_DIS_REG_ADD)));
  page.replace(
      "{SWITCH_DIS_INPUT_1}",
      buildInputField(getFloatValue(SWITCH_DIS_VALUE_BITWISE_CHOOSE),
                      getFloatValue(SWITCH_DIS_VALUE_BITWISE_STORAGE)));
  page.replace("{SWITCH_DIS_VALUE}",
               getFloatValue(SWITCH_DIS_VALUE_BITWISE_CHOOSE) == 1 ? "selected"
                                                                   : "");
  page.replace("{SWITCH_DIS_BITWISE}",
               getFloatValue(SWITCH_DIS_VALUE_BITWISE_CHOOSE) == 2 ? "selected"
                                                                   : "");

  // CONTROL ON
  page.replace("{ON1_REG_1}", String(getFloatValue(CONTROL_ON_REG_ADD)));
  page.replace(
      "{ON1_INPUT_1}",
      buildInputField(getFloatValue(CONTROL_ON_VALUE_BITWISE_CHOOSE),
                      getFloatValue(CONTROL_ON_VALUE_BITWISE_STORAGE)));
  page.replace("{ON1_VALUE}",
               getFloatValue(CONTROL_ON_VALUE_BITWISE_CHOOSE) == 1 ? "selected"
                                                                   : "");
  page.replace("{ON1_BITWISE}",
               getFloatValue(CONTROL_ON_VALUE_BITWISE_CHOOSE) == 2 ? "selected"
                                                                   : "");

  // CONTROL OFF
  page.replace("{OFF1_REG_1}", String(getFloatValue(CONTROL_OFF_REG_ADD)));
  page.replace(
      "{OFF1_INPUT_1}",
      buildInputField(getFloatValue(CONTROL_OFF_VALUE_BITWISE_CHOOSE),
                      getFloatValue(CONTROL_OFF_VALUE_BITWISE_STORAGE)));
  page.replace("{OFF1_VALUE}",
               getFloatValue(CONTROL_OFF_VALUE_BITWISE_CHOOSE) == 1 ? "selected"
                                                                    : "");
  page.replace("{OFF1_BITWISE}",
               getFloatValue(CONTROL_OFF_VALUE_BITWISE_CHOOSE) == 2 ? "selected"
                                                                    : "");

  // EMERGENCY
  page.replace("{EMERGENCY_SHUTDOWN_REG_1}",
               String(getFloatValue(EMERGENCY_SHUTDOWN_REG_ADD)));
  page.replace(
      "{EMERGENCY_SHUTDOWN_INPUT_1}",
      buildInputField(getFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_CHOOSE),
                      getFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_STORAGE)));
  page.replace("{EMERGENCY_SHUTDOWN_VALUE}",
               getFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_CHOOSE) == 1
                   ? "selected"
                   : "");
  page.replace("{EMERGENCY_SHUTDOWN_BITWISE}",
               getFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_CHOOSE) == 2
                   ? "selected"
                   : "");

  // SEND PAGE
  config_server.send(200, "text/html", page);
}
#endif
void handleSave() {
  /* -------------------- STATUS BLOCK -------------------- */
  if (config_server.hasArg("status")) {
    String status = config_server.arg("status");

    int logic =
        config_server.hasArg("logic") ? config_server.arg("logic").toInt() : 0;

    if (status == "off") {
      setFloatValue(OFF_REG_ADD, config_server.arg("reg").toInt());
      setFloatValue(OFF_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method").toInt());
      setFloatValue(OFF_VALUE_BITWISE_STORAGE,
                    config_server.arg("input").toInt());
      setFloatValue(OFF_INVERTOR_METHOD, logic);

      setFloatValue(OFF_REG_ADD_2, config_server.arg("reg2").toInt());
      setFloatValue(OFF_VALUE_BITWISE_CHOOSE_2,
                    config_server.arg("method2").toInt());
      setFloatValue(OFF_VALUE_BITWISE_STORAGE_2,
                    config_server.arg("input2").toInt());
    } else if (status == "on") {
      setFloatValue(ON_REG_ADD, config_server.arg("reg").toInt());
      setFloatValue(ON_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method").toInt());
      setFloatValue(ON_VALUE_BITWISE_STORAGE,
                    config_server.arg("input").toInt());
      setFloatValue(ON_INVERTOR_METHOD, logic);

      setFloatValue(ON_REG_ADD_2, config_server.arg("reg2").toInt());
      setFloatValue(ON_VALUE_BITWISE_CHOOSE_2,
                    config_server.arg("method2").toInt());
      setFloatValue(ON_VALUE_BITWISE_STORAGE_2,
                    config_server.arg("input2").toInt());
    } else if (status == "fault") {
      setFloatValue(FAULT_REG_ADD, config_server.arg("reg").toInt());
      setFloatValue(FAULT_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method").toInt());
      setFloatValue(FAULT_VALUE_BITWISE_STORAGE,
                    config_server.arg("input").toInt());
      setFloatValue(FAULT_INVERTOR_METHOD, logic);

      if (logic == 3) {
        setFloatValue(FAULT_REG_ADD_2, -1);
        setFloatValue(FAULT_VALUE_BITWISE_CHOOSE_2, -1);
        setFloatValue(FAULT_VALUE_BITWISE_STORAGE_2, -1);
      } else {
        setFloatValue(FAULT_REG_ADD_2, config_server.arg("reg2").toInt());
        setFloatValue(FAULT_VALUE_BITWISE_CHOOSE_2,
                      config_server.arg("method2").toInt());
        setFloatValue(FAULT_VALUE_BITWISE_STORAGE_2,
                      config_server.arg("input2").toInt());
      }
    } else if (status == "other") {
      setFloatValue(OTHERS_REG_ADD, config_server.arg("reg").toInt());
      setFloatValue(OTHERS_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method").toInt());
      setFloatValue(OTHERS_VALUE_BITWISE_STORAGE,
                    config_server.arg("input").toInt());
      setFloatValue(OTHERS_INVERTOR_METHOD, logic);

      setFloatValue(OTHERS_REG_ADD_2, config_server.arg("reg2").toInt());
      setFloatValue(OTHERS_VALUE_BITWISE_CHOOSE_2,
                    config_server.arg("method2").toInt());
      setFloatValue(OTHERS_VALUE_BITWISE_STORAGE_2,
                    config_server.arg("input2").toInt());
    }
  }

  /* -------------------- CONTROL BLOCK -------------------- */
  if (config_server.hasArg("status_1")) {
    String status_1 = config_server.arg("status_1");

    if (status_1 == "Switch Enable") {
      setFloatValue(SWITCH_EN_REG_ADD, config_server.arg("reg_1").toInt());
      setFloatValue(SWITCH_EN_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method_1").toInt());
      setFloatValue(SWITCH_EN_VALUE_BITWISE_STORAGE,
                    config_server.arg("input_1").toInt());
    } else if (status_1 == "Switch dis") {
      setFloatValue(SWITCH_DIS_REG_ADD, config_server.arg("reg_1").toInt());
      setFloatValue(SWITCH_DIS_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method_1").toInt());
      setFloatValue(SWITCH_DIS_VALUE_BITWISE_STORAGE,
                    config_server.arg("input_1").toInt());
    } else if (status_1 == "on") {
      setFloatValue(CONTROL_ON_REG_ADD, config_server.arg("reg_1").toInt());
      setFloatValue(CONTROL_ON_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method_1").toInt());
      setFloatValue(CONTROL_ON_VALUE_BITWISE_STORAGE,
                    config_server.arg("input_1").toInt());
    } else if (status_1 == "off") {
      setFloatValue(CONTROL_OFF_REG_ADD, config_server.arg("reg_1").toInt());
      setFloatValue(CONTROL_OFF_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method_1").toInt());
      setFloatValue(CONTROL_OFF_VALUE_BITWISE_STORAGE,
                    config_server.arg("input_1").toInt());
    } else if (status_1 == "Emergency Shutdown") {
      setFloatValue(EMERGENCY_SHUTDOWN_REG_ADD,
                    config_server.arg("reg_1").toInt());
      setFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_CHOOSE,
                    config_server.arg("method_1").toInt());
      setFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_STORAGE,
                    config_server.arg("input_1").toInt());
    }
  }

  setFloatValue(SAVE_CONFIG, 1);
  config_server.send(200, "text/plain", "Saved successfully");
}

// void handleSave()
// {

//   if (config_server.hasArg("status"))
//   {
//     String status = config_server.arg("status");

//     int reg = config_server.arg("reg").toInt();
//     int method = config_server.arg("method").toInt();
//     int input = config_server.arg("input").toInt();
//     int logic = config_server.hasArg("logic") ?
//     config_server.arg("logic").toInt() : 0; int reg2 =
//     config_server.arg("reg2").toInt(); int method2 =
//     config_server.arg("method2").toInt(); int input2 =
//     config_server.arg("input2").toInt();

//     if (status == "off")
//     {
//       setFloatValue(OFF_REG_ADD, reg);
//       setFloatValue(OFF_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(OFF_VALUE_BITWISE_STORAGE, input);
//       setFloatValue(OFF_INVERTOR_METHOD, logic);
//       setFloatValue(OFF_REG_ADD_2, reg2);
//       setFloatValue(OFF_VALUE_BITWISE_CHOOSE_2, method2);
//       setFloatValue(OFF_VALUE_BITWISE_STORAGE_2, input2);
//     }
//     else if (status == "on")
//     {
//       setFloatValue(ON_REG_ADD, reg);
//       setFloatValue(ON_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(ON_VALUE_BITWISE_STORAGE, input);
//       setFloatValue(ON_INVERTOR_METHOD, logic);
//       setFloatValue(ON_REG_ADD_2, reg2);
//       setFloatValue(ON_VALUE_BITWISE_CHOOSE_2, method2);
//       setFloatValue(ON_VALUE_BITWISE_STORAGE_2, input2);
//     }
//     else if (status == "fault")
//     {
//       setFloatValue(FAULT_REG_ADD, reg);
//       setFloatValue(FAULT_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(FAULT_VALUE_BITWISE_STORAGE, input);
//       setFloatValue(FAULT_INVERTOR_METHOD, logic);

//       if (logic == 3)
//       {
//         setFloatValue(FAULT_REG_ADD_2, -1);
//         setFloatValue(FAULT_VALUE_BITWISE_CHOOSE_2, -1);
//         setFloatValue(FAULT_VALUE_BITWISE_STORAGE_2, -1);
//       }
//       else
//       {
//         setFloatValue(FAULT_REG_ADD_2, reg2);
//         setFloatValue(FAULT_VALUE_BITWISE_CHOOSE_2, method2);
//         setFloatValue(FAULT_VALUE_BITWISE_STORAGE_2, input2);
//       }
//     }
//     else if (status == "other")
//     {
//       setFloatValue(OTHERS_REG_ADD, reg);
//       setFloatValue(OTHERS_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(OTHERS_VALUE_BITWISE_STORAGE, input);
//       setFloatValue(OTHERS_INVERTOR_METHOD, logic);
//       setFloatValue(OTHERS_REG_ADD_2, reg2);
//       setFloatValue(OTHERS_VALUE_BITWISE_CHOOSE_2, method2);
//       setFloatValue(OTHERS_VALUE_BITWISE_STORAGE_2, input2);
//     }
//   }

//   if (config_server.hasArg("status_1"))
//   {
//     String status_1 = config_server.arg("status_1");

//     int reg = config_server.arg("reg_1").toInt();
//     int method = config_server.arg("method_1").toInt();
//     int input = config_server.arg("input_1").toInt();

//     if (status_1 == "Switch Enable")
//     {
//       setFloatValue(SWITCH_EN_REG_ADD, reg);
//       setFloatValue(SWITCH_EN_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(SWITCH_EN_VALUE_BITWISE_STORAGE, input);
//     }
//     else if (status_1 == "Switch dis")
//     {
//       setFloatValue(SWITCH_DIS_REG_ADD, reg);
//       setFloatValue(SWITCH_DIS_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(SWITCH_DIS_VALUE_BITWISE_STORAGE, input);
//     }
//     else if (status_1 == "on")
//     {
//       setFloatValue(CONTROL_ON_REG_ADD, reg);
//       setFloatValue(CONTROL_ON_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(CONTROL_ON_VALUE_BITWISE_STORAGE, input);
//     }
//     else if (status_1 == "off")
//     {
//       setFloatValue(CONTROL_OFF_REG_ADD, reg);
//       setFloatValue(CONTROL_OFF_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(CONTROL_OFF_VALUE_BITWISE_STORAGE, input);
//     }
//     else if (status_1 == "Emergency Shutdown")
//     {
//       setFloatValue(EMERGENCY_SHUTDOWN_REG_ADD, reg);
//       setFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_CHOOSE, method);
//       setFloatValue(EMERGENCY_SHUTDOWN_VALUE_BITWISE_STORAGE, input);
//     }
//   }
//   setFloatValue(SAVE_CONFIG, 1);
//   config_server.send(200, "text/plain", "Saved successfully");
// }

void handlefault_status2() {
  String page = invertorFault2;
  int currentReq = (int)getFloatValue(FT2_REQ);
  page.replace("{reqId_fault2_1}", currentReq == 1 ? "selected" : "");
  page.replace("{reqId_fault2_2}", currentReq == 2 ? "selected" : "");
  page.replace("{reqId_fault2_3}", currentReq == 3 ? "selected" : "");
  page.replace("{reqId_fault2_4}", currentReq == 4 ? "selected" : "");
  page.replace("{reqId_fault2_5}", currentReq == 5 ? "selected" : "");

  page.replace("{FL20_REG}", String(getFloatValue(FL20_REG_ADD)));
  page.replace("{FL20_INPUT}",
               buildInputField(getFloatValue(FL20_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL20_VALUE_BITWISE_STORAGE)));
  page.replace("{FL20_REG2}", String(getFloatValue(FL20_REG_ADD_2)));
  page.replace("{FL20_INPUT2}",
               buildInputField2(getFloatValue(FL20_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL20_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL20_VALUE2}", getFloatValue(FL20_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL20_BITWISE2}",
               getFloatValue(FL20_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL20_VALUE}",
               getFloatValue(FL20_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL20_BITWISE}",
               getFloatValue(FL20_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL20_AND}",
               getFloatValue(FL20_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL20_OR}",
               getFloatValue(FL20_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL20_SINGLE}",
               getFloatValue(FL20_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL20_EXTRA_STYLE}",
               getFloatValue(FL20_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL21_REG}", String(getFloatValue(FL21_REG_ADD)));
  page.replace("{FL21_INPUT}",
               buildInputField(getFloatValue(FL21_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL21_VALUE_BITWISE_STORAGE)));
  page.replace("{FL21_REG2}", String(getFloatValue(FL21_REG_ADD_2)));
  page.replace("{FL21_INPUT2}",
               buildInputField2(getFloatValue(FL21_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL21_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL21_VALUE2}", getFloatValue(FL21_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL21_BITWISE2}",
               getFloatValue(FL21_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL21_VALUE}",
               getFloatValue(FL21_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL21_BITWISE}",
               getFloatValue(FL21_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL21_AND}",
               getFloatValue(FL21_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL21_OR}",
               getFloatValue(FL21_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL21_SINGLE}",
               getFloatValue(FL21_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL21_EXTRA_STYLE}",
               getFloatValue(FL21_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL22_REG}", String(getFloatValue(FL22_REG_ADD)));
  page.replace("{FL22_INPUT}",
               buildInputField(getFloatValue(FL22_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL22_VALUE_BITWISE_STORAGE)));
  page.replace("{FL22_REG2}", String(getFloatValue(FL22_REG_ADD_2)));
  page.replace("{FL22_INPUT2}",
               buildInputField2(getFloatValue(FL22_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL22_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL22_VALUE2}", getFloatValue(FL22_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL22_BITWISE2}",
               getFloatValue(FL22_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL22_VALUE}",
               getFloatValue(FL22_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL22_BITWISE}",
               getFloatValue(FL22_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL22_AND}",
               getFloatValue(FL22_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL22_OR}",
               getFloatValue(FL22_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL22_SINGLE}",
               getFloatValue(FL22_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL22_EXTRA_STYLE}",
               getFloatValue(FL22_INVERTOR_METHOD) == 3 ? "-" : "");

  config_server.send(200, "text/html", page);
}
void handlefault_status1() {
  String page = invertorFault1;
  int currentReq = (int)getFloatValue(FT1_REQ);

  page.replace("{reqId_fault1_1}", currentReq == 1 ? "selected" : "");
  page.replace("{reqId_fault1_2}", currentReq == 2 ? "selected" : "");
  page.replace("{reqId_fault1_3}", currentReq == 3 ? "selected" : "");
  page.replace("{reqId_fault1_4}", currentReq == 4 ? "selected" : "");
  page.replace("{reqId_fault1_5}", currentReq == 5 ? "selected" : "");

  page.replace("{FL10_REG}", String(getFloatValue(FL10_REG_ADD)));
  page.replace("{FL10_INPUT}",
               buildInputField(getFloatValue(FL10_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL10_VALUE_BITWISE_STORAGE)));
  page.replace("{FL10_REG2}", String(getFloatValue(FL10_REG_ADD_2)));
  page.replace("{FL10_INPUT2}",
               buildInputField2(getFloatValue(FL10_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL10_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL10_VALUE2}", getFloatValue(FL10_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL10_BITWISE2}",
               getFloatValue(FL10_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL10_VALUE}",
               getFloatValue(FL10_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL10_BITWISE}",
               getFloatValue(FL10_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL10_AND}",
               getFloatValue(FL10_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL10_OR}",
               getFloatValue(FL10_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL10_SINGLE}",
               getFloatValue(FL10_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL10_EXTRA_STYLE}",
               getFloatValue(FL10_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL11_REG}", String(getFloatValue(FL11_REG_ADD)));
  page.replace("{FL11_INPUT}",
               buildInputField(getFloatValue(FL11_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL11_VALUE_BITWISE_STORAGE)));
  page.replace("{FL11_REG2}", String(getFloatValue(FL11_REG_ADD_2)));
  page.replace("{FL11_INPUT2}",
               buildInputField2(getFloatValue(FL11_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL11_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL11_VALUE2}", getFloatValue(FL11_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL11_BITWISE2}",
               getFloatValue(FL11_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL11_VALUE}",
               getFloatValue(FL11_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL11_BITWISE}",
               getFloatValue(FL11_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL11_AND}",
               getFloatValue(FL11_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL11_OR}",
               getFloatValue(FL11_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL11_SINGLE}",
               getFloatValue(FL11_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL11_EXTRA_STYLE}",
               getFloatValue(FL11_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL12_REG}", String(getFloatValue(FL12_REG_ADD)));
  page.replace("{FL12_INPUT}",
               buildInputField(getFloatValue(FL12_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL12_VALUE_BITWISE_STORAGE)));
  page.replace("{FL12_REG2}", String(getFloatValue(FL12_REG_ADD_2)));
  page.replace("{FL12_INPUT2}",
               buildInputField2(getFloatValue(FL12_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL12_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL12_VALUE2}", getFloatValue(FL12_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL12_BITWISE2}",
               getFloatValue(FL12_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL12_VALUE}",
               getFloatValue(FL12_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL12_BITWISE}",
               getFloatValue(FL12_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL12_AND}",
               getFloatValue(FL12_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL12_OR}",
               getFloatValue(FL12_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL12_SINGLE}",
               getFloatValue(FL12_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL12_EXTRA_STYLE}",
               getFloatValue(FL12_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL13_REG}", String(getFloatValue(FL13_REG_ADD)));
  page.replace("{FL13_INPUT}",
               buildInputField(getFloatValue(FL13_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL13_VALUE_BITWISE_STORAGE)));
  page.replace("{FL13_REG2}", String(getFloatValue(FL13_REG_ADD_2)));
  page.replace("{FL13_INPUT2}",
               buildInputField2(getFloatValue(FL13_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL13_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL13_VALUE2}", getFloatValue(FL13_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL13_BITWISE2}",
               getFloatValue(FL13_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL13_VALUE}",
               getFloatValue(FL13_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL13_BITWISE}",
               getFloatValue(FL13_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL13_AND}",
               getFloatValue(FL13_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL13_OR}",
               getFloatValue(FL13_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL13_SINGLE}",
               getFloatValue(FL13_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL13_EXTRA_STYLE}",
               getFloatValue(FL13_INVERTOR_METHOD) == 3 ? "-" : "");

  config_server.send(200, "text/html", page);
}
void handlefault_status3() {
  String page = invertorFault3;

  int currentReq = (int)getFloatValue(FT3_REQ);
  page.replace("{reqId_fault3_1}", currentReq == 1 ? "selected" : "");
  page.replace("{reqId_fault3_2}", currentReq == 2 ? "selected" : "");
  page.replace("{reqId_fault3_3}", currentReq == 3 ? "selected" : "");
  page.replace("{reqId_fault3_4}", currentReq == 4 ? "selected" : "");
  page.replace("{reqId_fault3_5}", currentReq == 5 ? "selected" : "");

  page.replace("{FL30_REG}", String(getFloatValue(FL30_REG_ADD)));
  page.replace("{FL30_INPUT}",
               buildInputField(getFloatValue(FL30_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL30_VALUE_BITWISE_STORAGE)));
  page.replace("{FL30_REG2}", String(getFloatValue(FL30_REG_ADD_2)));
  page.replace("{FL30_INPUT2}",
               buildInputField2(getFloatValue(FL30_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL30_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL30_VALUE2}", getFloatValue(FL30_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL30_BITWISE2}",
               getFloatValue(FL30_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL30_VALUE}",
               getFloatValue(FL30_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL30_BITWISE}",
               getFloatValue(FL30_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL30_AND}",
               getFloatValue(FL30_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL30_OR}",
               getFloatValue(FL30_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL30_SINGLE}",
               getFloatValue(FL30_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL30_EXTRA_STYLE}",
               getFloatValue(FL30_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL31_REG}", String(getFloatValue(FL31_REG_ADD)));
  page.replace("{FL31_INPUT}",
               buildInputField(getFloatValue(FL31_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL31_VALUE_BITWISE_STORAGE)));
  page.replace("{FL31_REG2}", String(getFloatValue(FL31_REG_ADD_2)));
  page.replace("{FL31_INPUT2}",
               buildInputField2(getFloatValue(FL31_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL31_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL31_VALUE2}", getFloatValue(FL31_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL31_BITWISE2}",
               getFloatValue(FL31_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL31_VALUE}",
               getFloatValue(FL31_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL31_BITWISE}",
               getFloatValue(FL31_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL31_AND}",
               getFloatValue(FL31_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL31_OR}",
               getFloatValue(FL31_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL31_SINGLE}",
               getFloatValue(FL31_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL31_EXTRA_STYLE}",
               getFloatValue(FL31_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL32_REG}", String(getFloatValue(FL32_REG_ADD)));
  page.replace("{FL32_INPUT}",
               buildInputField(getFloatValue(FL32_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL32_VALUE_BITWISE_STORAGE)));
  page.replace("{FL32_REG2}", String(getFloatValue(FL32_REG_ADD_2)));
  page.replace("{FL32_INPUT2}",
               buildInputField2(getFloatValue(FL32_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL32_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL32_VALUE2}", getFloatValue(FL32_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL32_BITWISE2}",
               getFloatValue(FL32_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL32_VALUE}",
               getFloatValue(FL32_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL32_BITWISE}",
               getFloatValue(FL32_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL32_AND}",
               getFloatValue(FL32_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL32_OR}",
               getFloatValue(FL32_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL32_SINGLE}",
               getFloatValue(FL32_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL32_EXTRA_STYLE}",
               getFloatValue(FL32_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL33_REG}", String(getFloatValue(FL33_REG_ADD)));
  page.replace("{FL33_INPUT}",
               buildInputField(getFloatValue(FL33_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL33_VALUE_BITWISE_STORAGE)));
  page.replace("{FL33_REG2}", String(getFloatValue(FL33_REG_ADD_2)));
  page.replace("{FL33_INPUT2}",
               buildInputField2(getFloatValue(FL33_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL33_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL33_VALUE2}", getFloatValue(FL33_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL33_BITWISE2}",
               getFloatValue(FL33_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL33_VALUE}",
               getFloatValue(FL33_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL33_BITWISE}",
               getFloatValue(FL33_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL33_AND}",
               getFloatValue(FL33_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL33_OR}",
               getFloatValue(FL33_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL33_SINGLE}",
               getFloatValue(FL33_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL33_EXTRA_STYLE}",
               getFloatValue(FL33_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL34_REG}", String(getFloatValue(FL34_REG_ADD)));
  page.replace("{FL34_INPUT}",
               buildInputField(getFloatValue(FL34_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL34_VALUE_BITWISE_STORAGE)));
  page.replace("{FL34_REG2}", String(getFloatValue(FL34_REG_ADD_2)));
  page.replace("{FL34_INPUT2}",
               buildInputField2(getFloatValue(FL34_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL34_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL34_VALUE2}", getFloatValue(FL34_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL34_BITWISE2}",
               getFloatValue(FL34_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL34_VALUE}",
               getFloatValue(FL34_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL34_BITWISE}",
               getFloatValue(FL34_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL34_AND}",
               getFloatValue(FL34_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL34_OR}",
               getFloatValue(FL34_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL34_SINGLE}",
               getFloatValue(FL34_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL34_EXTRA_STYLE}",
               getFloatValue(FL34_INVERTOR_METHOD) == 3 ? "-" : "");
  config_server.send(200, "text/html", page);
}
void handlefault_status4() {
  String page = invertorFault4;
  int currentReq = (int)getFloatValue(FT4_REQ);
  page.replace("{reqId_fault4_1}", currentReq == 1 ? "selected" : "");
  page.replace("{reqId_fault4_2}", currentReq == 2 ? "selected" : "");
  page.replace("{reqId_fault4_3}", currentReq == 3 ? "selected" : "");
  page.replace("{reqId_fault4_4}", currentReq == 4 ? "selected" : "");
  page.replace("{reqId_fault4_5}", currentReq == 5 ? "selected" : "");

  page.replace("{FL40_REG}", String(getFloatValue(FL40_REG_ADD)));
  page.replace("{FL40_INPUT}",
               buildInputField(getFloatValue(FL40_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL40_VALUE_BITWISE_STORAGE)));
  page.replace("{FL40_REG2}", String(getFloatValue(FL40_REG_ADD_2)));
  page.replace("{FL40_INPUT2}",
               buildInputField2(getFloatValue(FL40_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL40_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL40_VALUE2}", getFloatValue(FL40_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL40_BITWISE2}",
               getFloatValue(FL40_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL40_VALUE}",
               getFloatValue(FL40_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL40_BITWISE}",
               getFloatValue(FL40_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL40_AND}",
               getFloatValue(FL40_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL40_OR}",
               getFloatValue(FL40_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL40_SINGLE}",
               getFloatValue(FL40_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL40_EXTRA_STYLE}",
               getFloatValue(FL40_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL41_REG}", String(getFloatValue(FL41_REG_ADD)));
  page.replace("{FL41_INPUT}",
               buildInputField(getFloatValue(FL41_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL41_VALUE_BITWISE_STORAGE)));
  page.replace("{FL41_REG2}", String(getFloatValue(FL41_REG_ADD_2)));
  page.replace("{FL41_INPUT2}",
               buildInputField2(getFloatValue(FL41_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL41_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL41_VALUE2}", getFloatValue(FL41_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL41_BITWISE2}",
               getFloatValue(FL41_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL41_VALUE}",
               getFloatValue(FL41_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL41_BITWISE}",
               getFloatValue(FL41_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL41_AND}",
               getFloatValue(FL41_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL41_OR}",
               getFloatValue(FL41_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL41_SINGLE}",
               getFloatValue(FL41_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL41_EXTRA_STYLE}",
               getFloatValue(FL41_INVERTOR_METHOD) == 3 ? "-" : "");
  config_server.send(200, "text/html", page);
}
void handlefault_status5() {
  String page = invertorFault5;
  int currentReq = (int)getFloatValue(FT5_REQ);
  page.replace("{reqId_fault5_1}", currentReq == 1 ? "selected" : "");
  page.replace("{reqId_fault5_2}", currentReq == 2 ? "selected" : "");
  page.replace("{reqId_fault5_3}", currentReq == 3 ? "selected" : "");
  page.replace("{reqId_fault5_4}", currentReq == 4 ? "selected" : "");
  page.replace("{reqId_fault5_5}", currentReq == 5 ? "selected" : "");

  page.replace("{FL50_REG}", String(getFloatValue(FL50_REG_ADD)));
  page.replace("{FL50_INPUT}",
               buildInputField(getFloatValue(FL50_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL50_VALUE_BITWISE_STORAGE)));
  page.replace("{FL50_REG2}", String(getFloatValue(FL50_REG_ADD_2)));
  page.replace("{FL50_INPUT2}",
               buildInputField2(getFloatValue(FL50_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL50_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL50_VALUE2}", getFloatValue(FL50_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL50_BITWISE2}",
               getFloatValue(FL50_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL50_VALUE}",
               getFloatValue(FL50_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL50_BITWISE}",
               getFloatValue(FL50_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL50_AND}",
               getFloatValue(FL50_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL50_OR}",
               getFloatValue(FL50_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL50_SINGLE}",
               getFloatValue(FL50_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL50_EXTRA_STYLE}",
               getFloatValue(FL50_INVERTOR_METHOD) == 3 ? "-" : "");

  page.replace("{FL51_REG}", String(getFloatValue(FL51_REG_ADD)));
  page.replace("{FL51_INPUT}",
               buildInputField(getFloatValue(FL51_VALUE_BITWISE_CHOOSE),
                               getFloatValue(FL51_VALUE_BITWISE_STORAGE)));
  page.replace("{FL51_REG2}", String(getFloatValue(FL51_REG_ADD_2)));
  page.replace("{FL51_INPUT2}",
               buildInputField2(getFloatValue(FL51_VALUE_BITWISE_CHOOSE_2),
                                getFloatValue(FL51_VALUE_BITWISE_STORAGE_2)));
  page.replace("{FL51_VALUE2}", getFloatValue(FL51_VALUE_BITWISE_CHOOSE_2) == 1
                                    ? "selected"
                                    : "");
  page.replace("{FL51_BITWISE2}",
               getFloatValue(FL51_VALUE_BITWISE_CHOOSE_2) == 2 ? "selected"
                                                               : "");
  page.replace("{FL51_VALUE}",
               getFloatValue(FL51_VALUE_BITWISE_CHOOSE) == 1 ? "selected" : "");
  page.replace("{FL51_BITWISE}",
               getFloatValue(FL51_VALUE_BITWISE_CHOOSE) == 2 ? "selected" : "");
  page.replace("{FL51_AND}",
               getFloatValue(FL51_INVERTOR_METHOD) == 1 ? "selected" : "");
  page.replace("{FL51_OR}",
               getFloatValue(FL51_INVERTOR_METHOD) == 2 ? "selected" : "");
  page.replace("{FL51_SINGLE}",
               getFloatValue(FL51_INVERTOR_METHOD) == 3 ? "selected" : "");
  page.replace("{FL51_EXTRA_STYLE}",
               getFloatValue(FL51_INVERTOR_METHOD) == 3 ? "-" : "");
  config_server.send(200, "text/html", page);
}

void handleReqId_inverter_Status() {
  if (config_server.hasArg("val")) {
    setFloatValue(INVERTER_STATUS_REQID, config_server.arg("val").toInt());
    setFloatValue(SAVE_CONFIG, 1);
    config_server.send(200, "text/plain", "Req ID saved");
  } else {
    config_server.send(400, "text/plain", "Missing val");
  }
}
void handleReqIdSave1() {
  if (config_server.hasArg("val")) {
    setFloatValue(FT1_REQ, config_server.arg("val").toInt());
    setFloatValue(SAVE_CONFIG, 1);
    config_server.send(200, "text/plain", "Req ID saved");
  } else {
    config_server.send(400, "text/plain", "Missing val");
  }
}

void handleReqIdSave2() {
  if (config_server.hasArg("val")) {
    setFloatValue(FT2_REQ, config_server.arg("val").toInt());
    setFloatValue(SAVE_CONFIG, 1);
    config_server.send(200, "text/plain", "Req ID saved");
  } else {
    config_server.send(400, "text/plain", "Missing val");
  }
}

void handleReqIdSave3() {
  if (config_server.hasArg("val")) {
    setFloatValue(FT3_REQ, config_server.arg("val").toInt());
    setFloatValue(SAVE_CONFIG, 1);
    config_server.send(200, "text/plain", "Req ID saved");
  } else {
    config_server.send(400, "text/plain", "Missing val");
  }
}

void handleReqIdSave4() {
  if (config_server.hasArg("val")) {
    setFloatValue(FT4_REQ, config_server.arg("val").toInt());
    setFloatValue(SAVE_CONFIG, 1);
    config_server.send(200, "text/plain", "Req ID saved");
  } else {
    config_server.send(400, "text/plain", "Missing val");
  }
}

void handleReqIdSave5() {
  if (config_server.hasArg("val")) {
    setFloatValue(FT5_REQ, config_server.arg("val").toInt());
    setFloatValue(SAVE_CONFIG, 1);
    config_server.send(200, "text/plain", "Req ID saved");
  } else {
    config_server.send(400, "text/plain", "Missing val");
  }
}

void handlefaultSave1() {
  if (config_server.arg("status") == "fl10") {
    setFloatValue(FL10_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL10_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL10_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL10_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL10_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL10_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL10_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl11") {
    setFloatValue(FL11_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL11_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL11_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL11_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL11_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL11_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL11_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl12") {
    setFloatValue(FL12_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL12_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL12_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL12_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL12_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL12_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL12_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl13") {
    setFloatValue(FL13_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL13_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL13_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL13_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL13_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL13_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL13_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  }

  setFloatValue(SAVE_CONFIG, 1);
  config_server.send(200, "text/plain", "Saved successfully");
}

void handlefaultSave2() {
  if (config_server.arg("status") == "fl20") {
    setFloatValue(FL20_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL20_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL20_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL20_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL20_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL20_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL20_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl21") {
    setFloatValue(FL21_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL21_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL21_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL21_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL21_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL21_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL21_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl22") {
    setFloatValue(FL22_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL22_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL22_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL22_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL22_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL22_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL22_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  }

  setFloatValue(SAVE_CONFIG, 1);
  config_server.send(200, "text/plain", "Saved successfully");
}

void handlefaultSave3() {
  if (config_server.arg("status") == "fl30") {
    setFloatValue(FL30_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL30_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL30_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL30_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL30_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL30_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL30_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl31") {
    setFloatValue(FL31_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL31_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL31_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL31_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL31_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL31_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL31_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl32") {
    setFloatValue(FL32_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL32_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL32_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL32_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL32_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL32_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL32_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl33") {
    setFloatValue(FL33_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL33_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL33_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL33_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL33_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL33_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL33_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl34") {
    setFloatValue(FL34_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL34_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL34_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL34_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL34_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL34_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL34_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  }

  setFloatValue(SAVE_CONFIG, 1);
  config_server.send(200, "text/plain", "Saved successfully");
}

void handlefaultSave4() {
  if (config_server.arg("status") == "fl40") {
    setFloatValue(FL40_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL40_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL40_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL40_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL40_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL40_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL40_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl41") {
    setFloatValue(FL41_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL41_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL41_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL41_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL41_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL41_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL41_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  }

  setFloatValue(SAVE_CONFIG, 1);
  config_server.send(200, "text/plain", "Saved successfully");
}
void handlefaultSave5() {
  if (config_server.arg("status") == "fl50") {
    setFloatValue(FL50_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL50_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL50_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL50_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL50_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL50_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL50_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  } else if (config_server.arg("status") == "fl51") {
    setFloatValue(FL51_REG_ADD, config_server.arg("reg").toInt());
    setFloatValue(FL51_VALUE_BITWISE_CHOOSE,
                  config_server.arg("method").toInt());
    setFloatValue(FL51_VALUE_BITWISE_STORAGE,
                  config_server.arg("input").toInt());
    setFloatValue(FL51_INVERTOR_METHOD, config_server.hasArg("logic")
                                            ? config_server.arg("logic").toInt()
                                            : 0);
    setFloatValue(FL51_REG_ADD_2, config_server.arg("reg2").toInt());
    setFloatValue(FL51_VALUE_BITWISE_CHOOSE_2,
                  config_server.arg("method2").toInt());
    setFloatValue(FL51_VALUE_BITWISE_STORAGE_2,
                  config_server.arg("input2").toInt());
  }

  setFloatValue(SAVE_CONFIG, 1);
  config_server.send(200, "text/plain", "Saved successfully");
}
#endif

void handleFormSubmission() {
  if (!((config_server.arg("baudrate").toInt() == 1200 ||
         config_server.arg("baudrate").toInt() == 2400 ||
         config_server.arg("baudrate").toInt() == 4800 ||
         config_server.arg("baudrate").toInt() == 9600 ||
         config_server.arg("baudrate").toInt() == 19200 ||
         config_server.arg("baudrate").toInt() == 38400 ||
         config_server.arg("baudrate").toInt() == 57600 ||
         config_server.arg("baudrate").toInt() == 115200) &&

        (config_server.arg("databit").toInt() == 7 ||
         config_server.arg("databit").toInt() == 8) &&

        (config_server.arg("stopBits").toInt() == 1 ||
         config_server.arg("stopBits").toInt() == 2) &&

        (config_server.arg("Parity").toInt() == 0 ||
         config_server.arg("Parity").toInt() == 1 ||
         config_server.arg("Parity").toInt() == 2))) {
    config_server.send(400, "text/plain", "Invalid parameters");
    return;
  }

  setFloatValue(BAUD, config_server.arg("baudrate").toInt());
  setFloatValue(DATABIT, config_server.arg("databit").toInt());
  setFloatValue(STOPBIT, config_server.arg("stopBits").toInt());
  setFloatValue(PARITY, config_server.arg("Parity").toInt());

  config_server.sendHeader("Location", "/485", true);
  config_server.send(303);
}