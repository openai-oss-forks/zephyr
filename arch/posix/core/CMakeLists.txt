# SPDX-License-Identifier: Apache-2.0

zephyr_library()
zephyr_library_sources(
  cpuhalt.c
  fatal.c
  irq.c
  thread.c
)

zephyr_library_sources_ifdef(CONFIG_USE_SWITCH switch.c)
zephyr_library_sources_ifndef(CONFIG_USE_SWITCH swap.c)

if(CONFIG_ARCH_POSIX_TRAP_ON_FATAL)
  target_sources(native_simulator INTERFACE fatal_trap.c)
endif()

zephyr_library_sources(
  posix_core_nsi.c
)
