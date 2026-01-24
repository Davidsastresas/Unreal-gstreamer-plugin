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