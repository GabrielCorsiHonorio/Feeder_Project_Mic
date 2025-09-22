#pragma once

enum State {
  CONNECTION,
  ACCESS_POINT,
  STAND_BY,
  FEEDER,
  LEVEL_GAUGE,
  DEEP_SLEEP,
};

extern State CurrentState;