# UE5 GStreamer plugin

[![Demo video](img/demo1.jpg)](https://www.youtube.com/watch?v=eCLCdaSIxBA)

## Getting Started

Tested with UE4 4.26, UE5 5.2 and GStreamer 1.18+

### Windows Setup

1. Download and install [GStreamer runtime and development packages](https://gstreamer.freedesktop.org/download/)
2. Make sure the `GSTREAMER_1_0_ROOT_MSVC_X86_64` environment variable is set after installation (or use the bundled ThirdParty version)
3. On every computer the plugin needs to run, GStreamer must be installed

### Linux Support

**Status: Experimental**

Linux support includes compatibility headers to work around glibc header conflicts between UE5's bundled clang toolchain (targets CentOS 7) and modern Linux distributions (Ubuntu 22.04+).

**Installation steps:**

1. Install GStreamer development packages:
```bash
sudo apt install libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev \
    libgstreamer-plugins-bad1.0-dev gstreamer1.0-plugins-base \
    gstreamer1.0-plugins-good gstreamer1.0-plugins-bad \
    gstreamer1.0-plugins-ugly gstreamer1.0-libav gstreamer1.0-tools \
    libunwind-dev
```

2. The plugin should build automatically with the binary UE5 distribution.

**Troubleshooting:**

If you encounter glibc-related compilation errors (e.g., `__glibc_clang_prereq is not defined`), try one of these options:

1. **Use native compiler** by setting environment variable before launching:
   ```bash
   export LINUX_USE_NATIVE_COMPILER=1
   ```

2. **Build UE5 from source** with the native toolchain

### Running

Launch project and hit play

## AppSink examples

Test pattern:
`videotestsrc pattern=snow ! video/x-raw,width=(int)512,height=(int)512,format=(string)RGBA,framerate=(fraction)30/1 ! appsink name=sink`

Play a local file:
`filesrc location=d:/video/doom.mp4 ! decodebin ! videoconvert ! video/x-raw,format=(string)RGBA ! videoconvert ! appsink name=sink`

Play URI:
`uridecodebin uri=http://images.nvidia.com/geforce-com/international/videos/doom/doom-nvidia-geforce-gtx-geforce-dot-com-vulkan-graphics-api-gameplay-video.mp4 ! videoconvert ! video/x-raw,format=(string)RGBA ! videoconvert ! appsink name=sink`

## AppSrc examples

Capture and stream render target:
`appsrc name=src caps=video/x-raw,width=(int)640,height=(int)480,format=(string)BGRA,framerate=(fraction)60/1 ! tcpserversink host=127.0.0.1 port=5000 sync=false`

Preview stream:
`gst-launch-1.0 -v tcpclientsrc host=127.0.0.1 port=5000 ! videoparse width=640 height=480 framerate=60/1 format=8 ! autovideoconvert ! autovideosink`
