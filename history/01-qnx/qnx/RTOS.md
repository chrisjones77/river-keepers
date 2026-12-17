# Native QNX RTOS integration

The game is a native QNX 2 application. It uses the operating system already
running on the ICON; it does not boot a replacement kernel.

Implemented now:

- QNX **Speech Administrator** is a separate OS task. The game attaches to
  system service 19 and uses synchronous `send`/reply messages containing
  12-byte LPC frames. The service owns the synthesizer and its interrupt work.
- QNX **timer services** supply the clock (`get_ticks`) and blocking timed
  waits (`set_timer`). The renderer does not spin waiting for an animation tick.
- QNX **scheduling** runs speech, device, network, filesystem and timer tasks
  alongside the application. Voice data comes through native
  QNX file I/O, including over the fileserver connection.
- The kernel's **trackball service** owns the hardware polling; the application
  reads its coordinate state through the ICON kernel API.
- The one-bit speaker has a small timer-1 interrupt routine. It saves registers,
  toggles the speaker pin and acknowledges the interrupt. Note sequencing is
  cooperative application work, serviced during rendering. The game saves and
  restores the previous vector on its normal Q exit.
- A software framebuffer is copied to the console's reserved hardware page.
  The console does not reserve the other hardware page for an application:
  using it corrupts QNX task memory. This backend deliberately never does so.

The renderer, challenge state machine, and musical score sequencer currently
share **one application process**. This is not a separate input/audio-server
architecture. Tested missions report no skipped notes, but expensive full
screen redraws still have noticeable latency. The guest acceptance harness
allows that latency rather than injecting state or bypassing challenges.

A next RTOS refactor can place timestamped input sampling and score sequencing
in owned QNX tasks, with bounded queues, explicit start/stop messages, parent
liveness checks, and a single device owner. That would preserve intermediate
trackball path samples and keep score sequencing independent of redraw cost.
It must retain captions, mute, reduced motion, exact challenge checks and
normal console/interrupt restoration. It is not necessary to replace the
existing speech service, and there is no reason to introduce modern QNX
Neutrino APIs into this QNX 2.05b application.
