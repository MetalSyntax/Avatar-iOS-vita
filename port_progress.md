# James Cameron's Avatar — Progreso del port (iOS → PS Vita)

## 2026-11-24 — Inicialización y runtime (todo offline; falta solo probar en consola)

### Hecho
- `psvita-toolkit init --ipa "IPA/AVATAR_v1.0.6_os221.ipa" --name "James Cameron's Avatar" --titleid PSVAVTR01 --slug avatar --vita-ip 192.168.3.15` (commit del scaffold).
- Binario `AVATAR`: armv6, **ARM**, stripped (273 symbols), no stub sections (every import through `__nl_symbol_ptr`), cryptid 0. MinimumOSVersion 2.2.1.
- Motor: Gameloft (`com.gameloft.AVATAR`) C++ on the in-house **`pig`** library (build path `/avr/project/iphone/AVATAR/../../../libs/pig`, uSTL containers) with **Lua 5.1** game states (`states`, `clev` packs). ObjC: `AppController` (delegate), `EAGLView`, `Accelerometer`.
- Arranque: No MainWindow nib: `UIApplicationMain` with delegate class `AppController`, which creates the window and `EAGLView`.
- Runtime iOS común sincronizado desde la maestra `Asphalt-Audi-RS3-iOS-vita` (`tools/sync_runtime.sh`); el boilerplate que copia el toolkit no se usa.
- `tools/ios_prep.py` → `rebase.bin` **23693** palabras, `binds.bin` **383** slots / 272 símbolos. Modo: clásico sin relocs (heurístico + estructural). Cobertura de `__text`: 92.6%; 850 candidatos rechazados (`DUDA` en `report.txt`).
- Cobertura de imports: todos resuelven (implementación, clase vacía autogenerada, NSString sintetizada o stub `unimpl` que lo registra).
- Audio: OpenAL (`alGenSources`) + AudioSession; sound data packed in `sounds` (custom container, decoded by the game).
- Video: No `MPMoviePlayerController` import: no videos.
- Controles: Touch + tilt (`Accelerometer` delegate) → left stick; `controls.txt` for on-screen buttons.
- Rotación del drawable: 1 (Info.plist has no orientation; the game calls `setStatusBarOrientation:animated:` — verify on console)
- Build OK: `psvita-toolkit build --preset debug` → `build/avatar.vpk`.
- Datos: `tools/stage_data.sh` → `ux0_data/avatar/`.

### Para probar en consola (Vita 192.168.3.15, VitaShell FTP 1337)
1. Instalar `build/avatar.vpk`.
2. `python3 -I tools/deploy_data.py` (sube `ux0_data/avatar/` → `ux0:data/avatar/`).
3. Requisitos: `kubridge.skprx` en `ur0:tai/config.txt` y `libshacccg.suprx`.
4. Si se cierra o queda en negro: `python3 -I tools/deploy_data.py --logs` y leer `logs/avatar_NNN.log` (+ `.psp2dmp`).
5. Rotación/filtro/pantalla: menú SELECT+START. Botones: `ux0:data/avatar/controls.txt` por FTP.

### Riesgos conocidos
- Stripped binary: crash triage relies on `otool -tV` + strings only.
- Imports only through non-lazy pointers: a missing bind shows as a call to 0 — check `binds.bin` coverage on the first crash.
