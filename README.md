# Villainz

![Villainz](docs/screenshots/villainz.png)

A wavetable and virtual-analogue synth for Akai MPC standalone, by GreasyCratez, with a white front panel, a blue-grey
screen and a parameter matrix with four steel knobs. The code, waves, wavetables and programs were made for this plugin.

**Status: 0.1.0, built and tested offline; tested on an MPC Key 61 (MPC OS 3.11).**

## What is in it
- 8 voices. Oscillators 1 and 2: pulse, saw, triangle, sine or one of 32 wavetables of 64 waves (made for this plugin).
  Oscillator 3: the four classic shapes. Sync (2 to 3), FM from any oscillator, noise, LFOs or envelopes, ring mod, noise.
- Two filters, parallel or serial: low, band and high pass and notch in 12 and 24 dB, two comb filters and a saturating
  four-pole low pass; drive with 13 curves; pan.
- Four envelopes (ADSR, two-stage decay, one shot, two loop modes), three LFOs, 16 matrix slots, 4 modifiers.
- Arpeggiator locked to the MPC's song position, 15 rhythms of our own and 16 user steps.
- Two effects in series: chorus, flanger, phaser, overdrive, triple; the second also delay, clocked delay, reverb.
- 64 programs.

## Pages (function keys)
1. **PLAY**: the panel. The keys beside the matrix step through oscillator 1-3, filter 1-2 and the modulation row
   (filter envelope, amp envelope, LFO, matrix); the screen follows. **Select** turns the screen's pages and the two knobs
   under the screen edit what it names. **Shift** swaps the screen between effects and arpeggiator. The four Q-Link
   columns are the four matrix columns (oscillator, filter, modulation, mix 1 / mix 2 / arp mode / clock). System Volume
   has its Q-Link on the MIX page.
2. **OSC** 1, 2, 3, MIX.
3. **FILTER** 1, 2.
4. **ENV / LFO**: filter and amp envelopes, envelopes 3 and 4, LFO 1 and 2, LFO 3 and amp.
5. **MATRIX**: slots 1-16, modifiers.
6. **FX and ARP**: effect 1, effect 2, arpeggiator, the 16 user steps.

MIDI in: notes, pitch bend, channel and poly pressure, CC 1, 2, 4, 64, 120, 121, 123; CC 16-19 are the Control W-Z
matrix sources.

## Building
`python tools/build_all.py` (needs the SDK, Pillow, NumPy, Zig). The panel pictures in `tools/chassis/` are checked in;
Blender is only needed to redraw them (`tools/panel_paint.py`, then `tools/render_plates.py`).
`python tools/qlink_notes.py` turns every Q-Linked parameter of the built library while notes play.

## Install

Needs MPC OS 3.10.1 or later, with Preferences, Enhancements (Beta), Enable Enhancements and External Plugin
Support. Copy `GreasyCratez - VST - Villainz` into a `VST2 Plugins` folder on a drive. It is an instrument: it does not
run on the MPC Sample.

## CPU
About 3 % of one PC core with eight voices held on the heaviest program. Not measured on an MPC.

## Limits

- Two reserved parameters, Osc3 WT Steps and FX1 P7, have no effect.
- The wavetables are our own 32; no user waves and no sample playback.
- No multi mode, MIDI out, SysEx or global pages.
- The filters, envelopes and effects are our own designs, not measured against any hardware unit.

## Changes

- **0.1.0** (2026-12-29): first public release.

## Contact

Found a bug? Open an issue here with the plugin version, your MPC model and MPC OS version.
Anything else: [support@greasy.wtf](mailto:support@greasy.wtf). New releases and announcements:
[Discord](https://greasy.wtf/discord). Made something with it? We love being tagged:
[X @GreasyCratez](https://x.com/GreasyCratez) · [Instagram @greasy.wtf](https://instagram.com/greasy.wtf) ·
[Reddit u/GreasyCratez](https://www.reddit.com/user/GreasyCratez/),
or post it in #show-and-tell on [Discord](https://greasy.wtf/discord).
All GreasyCratez plugins: [greasy.wtf/cratez](https://greasy.wtf/cratez) and [mpcplug.com](https://mpcplug.com).
The plugins are free. [Leave a tip](https://ko-fi.com/greazy).

## Licence
MIT licence, © 2026 GreasyCratez. Fonts in `tools/fonts` are under the SIL Open Font License.
