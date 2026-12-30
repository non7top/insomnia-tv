// Copyright 2026 insomniaTV Contributors. All rights reserved.

#include "state/SleepPipeline.h"

namespace InsomniaTV {

SleepPipeline::SleepPipeline(IClock& clock, SleepStateMachine& sleep,
                             IIrDriver& ir, const ConfigManager& config,
                             NetworkTvActions tv)
    : sleep_(sleep),
      ir_(ir),
      config_(config),
      tv_(tv),
      ramp_(
          clock, config.get().rampIntervalMin * 60000UL,
          config.get().maxRampStepsBeforePoweroff, [this] { volumeDown(); },
          [this] { sleep_.onRampComplete(); }) {
  sleep_.setRampStartCallback([this] { ramp_.start(); });
  sleep_.setRampCancelCallback([this] { ramp_.stop(); });
  sleep_.setPowerOffCallback([this] { powerOff(); });
}

void SleepPipeline::tick() {
  sleep_.tick();
  ramp_.tick();
}

void SleepPipeline::volumeDown() {
  if (tv_.isPaired()) {
    // The scheduler counts a step after this callback returns.
    tv_.volumeDown(ramp_.stepCount() + 1);
    return;
  }
  const Config& c = config_.get();
  ir_.send(c.irVolumeDownProtocol, c.irVolumeDownCode, c.irVolumeDownBits);
}

void SleepPipeline::powerOff() {
  if (tv_.isPaired()) {
    tv_.powerOff();
    return;
  }
  const Config& c = config_.get();
  ir_.send(c.irPowerProtocol, c.irPowerCode, c.irPowerBits);
}

}  // namespace InsomniaTV
