// Copyright 2026 insomniaTV Contributors. All rights reserved.

#ifndef SRC_NETWORK_WIFISETUP_H_
#define SRC_NETWORK_WIFISETUP_H_

#include <stdint.h>

#include <atomic>
#include <string>

#include "../config/DeviceCredentials.h"
#include "WifiWatchdog.h"

namespace InsomniaTV {

/**
 * @brief Manages WiFi configuration and initial setup portal.
 */
class WifiSetup {
public:
  WifiSetup();

  /**
   * @brief Initializes WiFi connection or starts AP portal if not configured.
   */
  void begin();

  /**
   * @brief Starts ArduinoOTA, only if the credentials are loaded. Call after
   * begin().
   */
  void beginOta(const DeviceCredentials& credentials);

  /**
   * @brief Checks if reset button is held for 10 seconds and resets WiFi if so.
   */
  void handleResetButton();

  /**
   * @brief True while the WiFi config (AP) portal is active, awaiting setup.
   *        Safe to poll from another task.
   */
  bool isPortalActive() const;

  /**
   * @brief One watchdog check; call about every 30 s from its own task.
   *        Pings the gateway and rejoins WiFi (or restarts) when the link is
   *        silently dead. No-op while the config portal is active.
   */
  void checkConnectivity();

private:
  void rejoinAvoidingCurrentAp();
  WifiWatchdog _watchdog;
  std::string getChipId();
  uint32_t _buttonPressStart;
  bool _isButtonPressed;
  bool _otaStarted = false;
  std::atomic<bool> _portalActive{false};
};

}  // namespace InsomniaTV

#endif  // SRC_NETWORK_WIFISETUP_H_
