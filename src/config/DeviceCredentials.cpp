// Copyright 2026 insomniaTV Contributors. All rights reserved.

#include "config/DeviceCredentials.h"

#include <string>

namespace InsomniaTV {

constexpr const char* DeviceCredentials::kUsername;
constexpr size_t DeviceCredentials::kGeneratedLength;
constexpr size_t DeviceCredentials::kMinLength;

bool DeviceCredentials::load(ICredentialStore& store,
                             const std::function<uint8_t()>& randomByte) {
  _password.clear();
  std::string stored;
  if (store.read(stored) && stored.size() >= kMinLength) {
    _password = stored;
    return true;
  }

  // 32 symbols, so masking a random byte is unbiased; no 0/o or 1/l.
  static const char kAlphabet[] = "abcdefghijkmnpqrstuvwxyz23456789";
  std::string generated;
  for (size_t i = 0; i < kGeneratedLength; i++) {
    generated += kAlphabet[randomByte() & 31];
  }
  // A password that would be lost on reboot is not accepted.
  std::string readBack;
  if (!store.write(generated) || !store.read(readBack) ||
      readBack != generated) {
    return false;
  }
  _password = generated;
  return true;
}

}  // namespace InsomniaTV
