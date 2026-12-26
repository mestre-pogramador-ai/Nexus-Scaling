# Trechos de logs — V0.1 Windows

Trechos dos testes controlados de 2026-12-26. Foram omitidas linhas com caminhos locais.

## title

```text
[2026-12-26T19:46:55.896Z] [INFO] [Presentation] Created DXGI Flip Model SwapChain (800x500, vsync=on)
[2026-12-26T19:46:56.310Z] [INFO] [WGC] Started WGC capture for "NEXUS V01 Controlled Test Target" (640x420)
[2026-12-26T19:46:56.333Z] [INFO] [WGC] Recreated capture frame pool to 626x413
[2026-12-26T19:46:57.879Z] [INFO] [WGC] Recreated capture frame pool to 786x493
[2026-12-26T19:47:09.928Z] [INFO] [V0.1] Target window closed; exiting cleanly.
[2026-12-26T19:47:09.928Z] [INFO] [V0.1] Shutting down capture and output window. Final metrics: in=786x493 out=800x500 rx=269 tx=269 drop=2 invalid=0 pool_recreate=2 resize=0 cap_fps=59.9 pres_fps=60.9 cpu_us=896
```

## hwnd

```text
[2026-12-26T19:46:55.920Z] [INFO] [Presentation] Created DXGI Flip Model SwapChain (640x360, vsync=off)
[2026-12-26T19:46:56.318Z] [INFO] [WGC] Started WGC capture for "NEXUS V01 Controlled Test Target" (640x420)
[2026-12-26T19:46:56.330Z] [INFO] [WGC] Recreated capture frame pool to 626x413
[2026-12-26T19:46:57.857Z] [INFO] [WGC] Recreated capture frame pool to 786x493
[2026-12-26T19:47:03.876Z] [INFO] [WGC] Recreated capture frame pool to 786x500
[2026-12-26T19:47:09.931Z] [INFO] [V0.1] Target window closed; exiting cleanly.
[2026-12-26T19:47:09.931Z] [INFO] [V0.1] Shutting down capture and output window. Final metrics: in=786x500 out=640x360 rx=619 tx=619 drop=2 invalid=0 pool_recreate=3 resize=0 cap_fps=60.0 pres_fps=60.0 cpu_us=515
```

## resize

```text
[2026-12-26T19:48:09.472Z] [INFO] [Presentation] Created DXGI Flip Model SwapChain (800x500, vsync=on)
[2026-12-26T19:48:09.861Z] [INFO] [WGC] Started WGC capture for "NEXUS V01 Controlled Test Target" (640x420)
[2026-12-26T19:48:09.875Z] [INFO] [WGC] Recreated capture frame pool to 626x413
[2026-12-26T19:48:11.248Z] [INFO] [Presentation] Resized SwapChain to 934x611
[2026-12-26T19:48:11.855Z] [INFO] [WGC] Recreated capture frame pool to 786x493
[2026-12-26T19:48:12.729Z] [INFO] [V0.1] Shutting down capture and output window. Final metrics: in=786x493 out=934x611 rx=165 tx=122 drop=2 invalid=0 pool_recreate=2 resize=1 cap_fps=60.0 pres_fps=60.0 cpu_us=505
```

## package

```text
[2026-12-26T19:53:45.387Z] [INFO] [Presentation] Created DXGI Flip Model SwapChain (800x500, vsync=on)
[2026-12-26T19:53:45.641Z] [INFO] [WGC] Started WGC capture for "NEXUS V01 Controlled Test Target" (640x420)
[2026-12-26T19:53:45.660Z] [INFO] [WGC] Recreated capture frame pool to 626x413
[2026-12-26T19:53:47.824Z] [INFO] [WGC] Recreated capture frame pool to 786x493
[2026-12-26T19:53:53.923Z] [INFO] [WGC] Recreated capture frame pool to 786x500
[2026-12-26T19:53:59.982Z] [INFO] [V0.1] Target window closed; exiting cleanly.
[2026-12-26T19:53:59.982Z] [INFO] [V0.1] Shutting down capture and output window. Final metrics: in=786x500 out=800x500 rx=550 tx=550 drop=7 invalid=0 pool_recreate=3 resize=0 cap_fps=59.8 pres_fps=59.8 cpu_us=796
```
