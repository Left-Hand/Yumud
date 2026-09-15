#include "gpio_primitive.hpp"

namespace ymd::lld{

void gpio_enable_rcc(void * inst, const Enable en);

void gpio_set_high(void * inst, uint32_t mask);

void gpio_set_low(void * inst, uint32_t mask);

void gpio_write_one(void * inst, uint32_t mask, BoolLevel level);

uint32_t gpio_read_all(void * inst);

uint32_t gpio_fix_mask(void * inst, uint32_t mask);

size_t gpio_fix_index(void * inst, size_t index);

void gpio_set_mode(void * p_inst, const size_t pin_index, const hal::GpioMode mode);

hal::PortSource inst_to_portsource(const void * inst);

void * portsource_to_inst(hal::PortSource port);

}