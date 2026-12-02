# MegaManZeroRecomp contributor notes

Use the pinned `gbarecomp` and `recomp-ui` submodules and the engine's shared
build, launcher and packaging services. The game owns its configuration, data
and game-specific hook bodies; shared mechanism belongs in the engine.

The native engine path is the default. LLE is one deliberate named build.
Do not edit generated code: change metadata or the shared recompiler and build
again, generating only inside the build tree. Keep original ROMs read-only.
Never commit ROMs, BIOS images, generated code, saves, logs or release binaries.

See the README for the shared build and release commands. Match any validation
to the changed behavior and preserve previously accepted individual checks.
