#ifndef SN74HC595_H
#define SN74HC595_H

#include <stdint.h>

namespace sn74hc595
{

constexpr uint32_t PIN_COUNT = 16;

void set_output(bool pins[PIN_COUNT]);
void set_all(bool value);

}; // namespace sn74hc595

#endif
