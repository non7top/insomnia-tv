// Copyright 2026 insomniaTV Contributors. All rights reserved.

#ifndef SRC_STATE_SLEEPPIPELINE_H_
#define SRC_STATE_SLEEPPIPELINE_H_

#include <cstdint>
#include <functional>

#include "../config/ConfigManager.h"
#include "../hal/IClock.h"
#include "../hal/IIrDriver.h"
#include "RampScheduler.h"
#include "SleepStateMachine.h"

namespace InsomniaTV {

// Network control of the TV; used instead of IR while isPaired() is true.
struct NetworkTvActions {
  std::function<bool()> isPaired;
  std::function<void()> powerOff;
  std::function<void(uint8_t step)> volumeDown;  // step counts from 1
};

/**
 * @brief Connects the sleep state machine to the volume ramp and to whatever
 *        actuates the TV.
 */
class SleepPipeline {
public:
  SleepPipeline(IClock& clock, SleepStateMachine& sleep, IIrDriver& ir,
                const ConfigManager& config, NetworkTvActions tv);
  SleepPipeline(const SleepPipeline&) = delete;
  SleepPipeline& operator=(const SleepPipeline&) = delete;

  void tick();

  RampScheduler& ramp() { return ramp_; }

private:
  void volumeDown();
  void powerOff();

  SleepStateMachine& sleep_;
  IIrDriver& ir_;
  const ConfigManager& config_;
  NetworkTvActions tv_;
  RampScheduler ramp_;
};

}  // namespace InsomniaTV

#endif  // SRC_STATE_SLEEPPIPELINE_H_
