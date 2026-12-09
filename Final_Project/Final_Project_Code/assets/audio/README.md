# Supplied audio assets

Generated from the user's seven local MP3s by tools/convert_audio.py. Original
filenames, SHA-256 hashes, sample counts and durations are in manifest.json.
The files use headerless IMA ADPCM: low nibble first, predictor/index initially 0,
mono 12,500 Hz. Decoder implementation is in src/drivers/audio/codec.h.
These files are embedded in the ground-station firmware via assets.S.in.
The basketball rim clip skips 2.58 seconds of quiet lead-in so its impact starts
at the simulated contact. This trim is retained when regenerating assets.
Use `tools/convert_audio.py --only basketball_rim` to regenerate just that clip.
