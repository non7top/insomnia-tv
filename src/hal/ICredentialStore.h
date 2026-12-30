// Copyright 2026 insomniaTV Contributors. All rights reserved.

#ifndef SRC_HAL_ICREDENTIALSTORE_H_
#define SRC_HAL_ICREDENTIALSTORE_H_

#include <string>

namespace InsomniaTV {

/**
 * @brief Persistent storage for the device password.
 */
class ICredentialStore {
public:
  virtual ~ICredentialStore() = default;

  // False when nothing is stored or the storage can't be read.
  virtual bool read(std::string& out) = 0;
  virtual bool write(const std::string& password) = 0;
};

}  // namespace InsomniaTV

#endif  // SRC_HAL_ICREDENTIALSTORE_H_
