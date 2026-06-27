# sndfile_toolbox — audio file I/O for Scilab

Read and write audio files (WAV, AIFF, AU, CAF, FLAC, Ogg Vorbis, Ogg Opus, MP3, …)
from Scilab via [libsndfile](https://libsndfile.github.io/libsndfile/). Functions:
`sfread`, `sfwrite`, `sfversion`, `sfsupportedformat`, `sfgetstring` / `sfsetstring`
(metadata), `sfgetbroadcastinfo` / `sfsetbroadcastinfo`.

## macOS (Apple Silicon) / Scilab 2027

This fork builds sndfile_toolbox from source on macOS arm64 against Homebrew libsndfile.

### Prerequisites

```sh
brew install libsndfile gettext
```

Instead of the bundled `thirdparty/<os>` tree, the build links Homebrew's
`libsndfile`; its codec chain (`libogg`, `libvorbis`, `libFLAC`, `libopus`,
`libmpg123`, `libmp3lame`) is pulled in transitively by absolute `/opt/homebrew`
path, so nothing else needs to be linked. The gateway resolves libsndfile's `sf_*`
symbols at runtime (Scilab links gateways with a flat namespace), so
`etc/sndfile_toolbox.start` `link()`s libsndfile when the toolbox loads.

### Build

```sh
scilab-cli -nb -f build_macos.sce
```

### Load & use

```scilab
exec('etc/sndfile_toolbox.start');

sr = 22050; t = (0:sr-1)/sr;
a  = [0.5*sin(2*%pi*440*t) ; 0.3*sin(2*%pi*660*t)]';   // frames-by-channels

sfwrite('tone.wav',  a, sr, 'wav-int16');              // <container>-<subtype>
sfwrite('tone.flac', a, sr, 'flac-int16');             // lossless
[b, rate, fmt] = sfread('tone.wav');
```

Format codes are `<container>-<subtype>` — container ∈ {`wav`, `wavx`, `aiff`, `au`,
`caf`, `flac`, `ogg`, …}, subtype ∈ {`int16`, `int24`, `int32`, `float`, `double`,
`vorbis`, …}. `sfsupportedformat()` lists the formats the linked libsndfile supports.

### What changed for the macOS port

- `sci_gateway/c/builder_gateway_c.sce` — `Darwin` branch: include + link Homebrew
  libsndfile (codecs resolve transitively), instead of the bundled thirdparty tree.
- `etc/sndfile_toolbox.start` — `Darwin` branch `link()`s Homebrew libsndfile on load
  so the gateway's `sf_*` symbols resolve at runtime.
- `sci_gateway/c/sci_sfwrite.c` — **fixed a multi-buffer write bug**: the de-interleave
  used a running index, which only works while the whole signal fits in one
  `BUFFER_FRAMES` (8192) buffer. For longer audio it walked into the wrong channel and
  scrambled the file. Now indexes column-major by `channel*rows + frameOffset`. (The
  upstream unit test only writes 10 frames, so it never exercised this path. The read
  side was already correct.)
- `build_macos.sce` — one-shot per-component build (orchestrators unstable here).

Verified headless on macOS arm64 / Scilab 2027 with 22050-frame stereo round-trips
(past the 8192-frame buffer boundary): `wav-int16` / `flac-int16` lossless (~3e-5),
`aiff-int32` (~5e-10), `wav-float` (~1e-8), `ogg-vorbis` lossy (~2e-2), plus metadata.

## License

See `license.txt`. libsndfile itself is LGPL — see <https://libsndfile.github.io/libsndfile/>.
