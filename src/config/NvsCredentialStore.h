// Copyright 2026 insomniaTV Contributors. All rights reserved.

#ifndef SRC_CONFIG_NVSCREDENTIALSTORE_H_
#define SRC_CONFIG_NVSCREDENTIALSTORE_H_

#if defined(ARDUINO)

#include <Preferences.h>

#include <string>

#include "../hal/ICredentialStore.h"

namespace InsomniaTV {

// NVS, not LittleFS: /api/files can read and overwrite anything on LittleFS.
class NvsCredentialStore : public ICredentialStore {
public:
  bool read(std::string& out) override {
    Preferences prefs;
    if (!prefs.begin("auth", true)) {
      return false;
    }
    String value = prefs.getString("password", "");
    prefs.end();
    out = value.c_str();
    return !out.empty();
  }

  bool write(const std::string& password) override {
    Preferences prefs;
    if (!prefs.begin("auth", false)) {
      return false;
    }
    bool ok = prefs.putString("password", password.c_str()) == password.size();
    prefs.end();
    return ok;
  }
};

}  // namespace InsomniaTV

#endif  // ARDUINO
#endif  // SRC_CONFIG_NVSCREDENTIALSTORE_H_
