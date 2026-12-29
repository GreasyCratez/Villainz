# Villainz 0.1.0: accuracy

"Original" is what the sources say about the instrument this one is modelled on (m manual, p photo, k widely known, o our
reading). Measured by `tests/probe.cpp` (test name) through `tools/probe.py`. No original hardware was available, so no
sound is compared by ear or measurement with a real unit. "match" is used only where a figure or a behaviour that a
source states was measured here.

| Control / behaviour | Source | Original | Ours | How measured | Verdict |
|---|---|---|---|---|---|
| Panel layout: plate, screen, two knobs, name, matrix, four encoders | p | as described | same order and places, scaled to 1280 x 628 | preview, by eye | near |
| Encoders | p | no pointer, endless | small dark mark, 270 degrees | preview | differs |
| Section keys and lamps | p, m | keys pick the edited section | keys cycle 1-2-3 / 1-2 / four rows | panel, by eye | differs (o) |
| Screen pages and Select / two knobs | m | edit menus | our own page list per section | panel (page 4 of filter = drive, curve) | differs |
| Voices | m | up to 25 | 8 | voicesAndMidi | differs |
| Multi mode, MIDI out, SysEx, Global, Utility | m | present | none | - | left out |
| A3 at 8' | m | 440 Hz | 440.00 Hz | pitches | match |
| Octave 128' to 1/2' | m | nine steps | nine steps (checked 32', 8', 2') | pitches | match |
| Detune | m | 1/128 semitone steps | +63 = 49.3 cent (49.2 expected) | pitches | match |
| Keytrack 0 % | m | every key = note 64 | 329.6 Hz on note 69 | pitches | match |
| Oscillator shapes | m | pulse, saw, triangle, sine; tables on 1 and 2 | same | aliasing | match |
| Wavetables | m | 68 tables, user waves, samples | 32 of our own, no user waves or samples | aliasing, positionSmooth | differs |
| Table aliasing at C7 | - | digital unit, not stated | worst -45.6 dB of all energy | aliasing | near |
| Saw / pulse / triangle aliasing at C7 | - | not stated | -37.6 / -38.0 / -37.9 dB | aliasing | near |
| Position sweep | o | stepped or interpolated | largest sample step 1.008 x that of still waves | positionSmooth | near |
| Sync 2 to 3 | m | slave restarts with osc 3 | period follows osc 3 (220.00 Hz) | oscExtras | match |
| FM | m | from any listed source | sideband appears with FM from osc 2 | oscExtras | near (depth is o) |
| Ring mod 1 x 2 | m | product | sum and difference, carrier gone | oscExtras | match |
| LP / HP slopes | m | 12 and 24 dB/oct | -12.8, -25.8, -11.7, -23.4 dB/oct | filters | match |
| Band pass | m | 12 and 24 dB (both sides) | -6.2 and -12.5 dB/oct on one side | filters | match |
| Notch | m | 12 and 24 dB | dip below -100 dB at cutoff | filters | near |
| Resonance peak | o | not stated | LP +13 dB, BP +9 dB, ladder +15 dB at 100 | filters | near (o) |
| Self-oscillation at cutoff 64 | m | 440 Hz | 439.3 Hz (12 and 24 dB), 440.0 Hz (four pole) | filters | match |
| Comb + tracks at cutoff 47 | m | plays the note | worst error 1.1 cent, notes 40..100 | combPitch | match |
| Comb - tracks at cutoff 59 | m | plays the note | worst error 1.1 cent | combPitch | match |
| Last filter type | m | a vintage wavetable-synth low pass | saturating four-pole ladder | filters | differs |
| Drive curves | m | 13 names | same names, our shapes | programs | near (o) |
| Serial / parallel | m | filter 1 into 2 or both side by side | serial 47 dB below parallel in the test patch | routing | match |
| Envelope modes | m | ADSR, ADS1DS2R, one shot, loop S1S2, loop all | same five | envelopes | match |
| Envelope times | o | not stated | 1 ms to 10 s | envelopes | unknown: our law |
| LFO speed 122 | m | an 8' tone at full keytrack | 329.6 Hz | matrixAndLfo | match |
| LFO clocked | m | 1280 bars to 1/48 | same ends, our middle steps | matrixAndLfo | near |
| Matrix amount | m | -64..63 | +32 mod wheel to pitch = 12 semitones | matrixAndLfo | near (scale is o) |
| Modifiers | m | 4, eight operations | same; wheel x constant checked | matrixAndLfo | near |
| Glide | m | four modes | four modes, rate law ours | voicesAndMidi | near |
| Unisono | m | dual to 6 | dual to 6 | voicesAndMidi | match |
| Arp grid | m | clocked | 1/16 steps within 0.68 ms of the song grid | arpTiming | match |
| Arp one shot | m | one pass | 8 steps for length 8 | arpTiming | match |
| Arp patterns | m | 15 factory rhythms | 15 of our own | arpTiming | differs |
| Arp overlap switch | m | present | none | - | left out |
| Effects | m | chorus, flanger, phaser, overdrive, triple, delay, reverb | same names, our algorithms | effects | near (o) |
| Clocked delay time | m | follows tempo | 1/8 at 120 = 250.0 ms | effects | match |
| Sample rates | - | one | 44.1 / 48 / 96 kHz same level and pitch | rates | - |
| CPU | - | own hardware | worst program 2.3 to 2.9 % of one PC core over several runs, 8 voices | speed | - |
