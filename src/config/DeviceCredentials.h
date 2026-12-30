// Copyright 2026 insomniaTV Contributors. All rights reserved.

#ifndef SRC_CONFIG_DEVICECREDENTIALS_H_
#define SRC_CONFIG_DEVICECREDENTIALS_H_

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

#include "../hal/ICredentialStore.h"

namespace InsomniaTV {

/**
 * @brief Per-device password shared by the web interface and ArduinoOTA.
 *
 * There is no default: until load() succeeds, ready() is false and both must
 * stay closed.
 */
class DeviceCredentials {
public:
  static constexpr const char* kUsername = "admin";
  static constexpr size_t kGeneratedLength = 16;
  static constexpr size_t kMinLength = 8;

  // Uses the stored password, generating and persisting one if there is none.
  bool load(ICredentialStore& store,
            const std::function<uint8_t()>& randomByte);

  bool ready() const { return !_password.empty(); }
  const std::string& password() const { return _password; }

private:
  std::string _password;
};

}  // namespace InsomniaTV

#endif  // SRC_CONFIG_DEVICECREDENTIALS_H_
