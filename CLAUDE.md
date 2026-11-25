# James Cameron's Avatar (iOS → PS Vita)

Port con **loader Mach-O + runtime Objective-C propios** (no soloader, no JNI). Leer `PORTING_PLAN.md`
antes de tocar nada; el estado y la bitácora están en `port_progress.md`.

## Estructura
- `source/` común a los ports iOS (maestra en `../Asphalt-Audi-RS3-iOS-vita/source`; sincronizar con
  `../Asphalt-Audi-RS3-iOS-vita/tools/sync_runtime.sh <este port>`). Propios: `source/port_config.h`, `source/patch.c`.
- `tools/ios_prep.py` (rebase.bin/binds.bin), `tools/nib_prep.py`, `tools/gen_cxx.py`,
  `tools/stage_data.sh` (arma `ux0_data/avatar/`), `tools/deploy_data.py` (FTP, `--logs`).
- En la Vita: `ux0:data/avatar/{game_app/, rebase.bin, binds.bin, nib.txt, controls.txt, Documents/, logs/}`.

## Reglas
- ABI iOS: softfp, r9 temporal (`-ffixed-r9`, llamar al juego con `call_guest`), pila alineada a 4 (`ml_align_call`).
- Crash: PC − 0x98000000 = dirección en el Mach-O. Dirección de datos < 0x02000000 = rebase faltante (`report.txt`).
- Arreglos del runtime: primero en la maestra, luego sync. Nada del IPA ni derivados al repo.
- Un bug por corrida de consola, guiado por el log. Nunca Vita3K ni hosttest.
