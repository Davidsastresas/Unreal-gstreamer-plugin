### Update 5 December 2024
Everything seems to be working now. Initial approach was c++, we were close to it but the branch was still very dirty origin/Lincesys/Gstreamer-PIPCamera, and we were having the issue of gstappsrc not getting properly the texture 2d from PIPCamera.

Anyway, we ended up doing it on blueprints. We ported from the BP_AppSrc all the neccesary bits on the blueprints:
- Construction script: set in pipeline pipeline config, name and autostart, and in gst app src set pipeline name
- In Event graph: after setup prop rotation movement place the block of create render target 2D, using texture width height and format as input, and then a set block with SceneCapture as target. Also, in the event tick, get front center camera actor rotation, and set it to scene capture-set world rotation
- SceneCapture, in the viewport, place it in the vehicle where the camera is supposed to be. Then in details: 
	  - Capture Source: Final Color ( with tone curve ) in Linear sRGB gamut
	  - Primitive Render Mode: Render Scene Primitives
	    
Remember to set the pipeline to:
```
appsrc name=src caps=video/x-raw,width=(int)1280,height=(int)720,format=(string)BGRA,framerate=(fraction)60/1 ! videoconvert ! x264enc tune=zerolatency ! rtph264pay ! udpsink host=127.0.0.1 port=5600 sync=false
```
So it works for QGC.

Also set texture format to:
```
RTF RGBA8 **SRGB**
```

### Update 24 January 2025 - Optimized Pipeline for Windows 11

The following pipeline works amazingly well on Windows 11, with improved latency and stability:

```
appsrc name=src is-live=true do-timestamp=true format=time block=false caps=video/x-raw,width=(int)1280,height=(int)720,format=(string)BGRA,framerate=(fraction)30/1 ! queue max-size-buffers=2 leaky=downstream ! videoconvert ! x264enc tune=zerolatency speed-preset=ultrafast bitrate=4000 ! rtph264pay config-interval=1 ! udpsink host=127.0.0.1 port=5600 sync=false async=false
```

**Key improvements over the basic pipeline:**
- `is-live=true do-timestamp=true format=time block=false` - Better live streaming behavior, non-blocking
- `queue max-size-buffers=2 leaky=downstream` - Prevents buffer buildup, drops old frames if needed
- `speed-preset=ultrafast bitrate=4000` - Fast encoding with good quality balance
- `config-interval=1` - Sends SPS/PPS with every keyframe for better stream recovery
- `async=false` - Reduces latency in the UDP sink

### Update 25 January 2025 - Linux/Vulkan Optimization

On Linux with Vulkan, the GPU-to-CPU texture readback (`ReadSurfaceData`) is significantly slower than on Windows/DX12. This causes severe performance issues (2-3 fps) at high resolutions.

**Key findings:**
- The bottleneck is NOT the GStreamer encoding pipeline, but the Unreal Engine `ReadSurfaceData` call
- Reducing resolution dramatically improves performance
- Using NVIDIA hardware encoder (`nvh264enc`) instead of `x264enc` helps but doesn't solve the readback bottleneck

**Linux-optimized pipeline (640x360 for good performance):**
```
appsrc name=src is-live=true do-timestamp=true format=time block=false caps=video/x-raw,width=(int)640,height=(int)360,format=(string)BGRA,framerate=(fraction)30/1 ! queue max-size-buffers=1 leaky=downstream ! videoconvert ! nvh264enc preset=low-latency zerolatency=true ! rtph264pay config-interval=1 ! udpsink host=127.0.0.1 port=5600 sync=false async=false
```

**Alternative resolutions to try:**
- 960x540 - Good balance of quality and performance
- 800x450 - Medium quality, better performance
- 640x360 - Lower quality, best performance

**Linux-specific engine settings:**
A `Platforms/Linux/Config/LinuxEngine.ini` file was created to disable Lumen GI and Virtual Shadow Maps, which consume too much VRAM on Vulkan and caused GPU out-of-memory crashes.

**Future optimization - GPU-side encoding:**
To achieve 4K streaming on Linux, the plugin would need to be modified to keep textures on GPU and encode directly with NVENC without CPU readback. This requires:
1. Using `FRHITexture2D` directly instead of `ReadSurfaceData`
2. Passing GPU texture to NVENC via CUDA interop
3. Significant refactoring of `GstAppSrcComponent`