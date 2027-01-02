# LGL Elsu Aim, ARM64

This project integrates the supplied Elsu skill-direction logic into the supplied LGL menu source. It targets offline or authorized community-server testing only.

## Target assumptions

- ABI: `arm64-v8a`
- IL2CPP image: `Project_d.dll`
- Elsu config ID: `196`
- Elsu aimed skill slot: `SLOT_SKILL_2` (`2`)
- Android API: 21 or newer
- NDK: `23.1.7779620` (r23b)

The supplied `dump.cs` uses 64-bit object layouts. The original menu was configured for ARMv7, so this project intentionally builds ARM64 only.

## Implemented behavior

- The aim toggle starts disabled.
- `SkillControlIndicator.GetUseSkillDirection(bool)` is hooked only to return an adjusted direction when Elsu skill 2 has a valid target.
- `CSkillButtonManager.UpdateLogic(int)` updates target state.
- Target candidates must be alive, visible, hostile, and within 25 world units.
- Target modes:
  - Lowest HP percentage
  - Lowest absolute HP
  - Nearest target
  - Nearest to the current facing direction while charging
- Moving targets receive a one-unit forward lead.
- Method addresses and field offsets resolve from IL2CPP metadata at runtime. The code does not depend on fixed RVAs.

## Dump mapping

The integration resolves these supplied-dump members:

- `Kyrios.KyriosFramework.get_actorManager()`
- `Kyrios.Actor.ActorManager.GetAllHeros()`
- `Kyrios.Actor.ActorLinker.get_position()`
- `Kyrios.Actor.ActorLinker.get_rotation()`
- `Kyrios.Actor.ActorLinker.get_logicMoveForward()`
- `Kyrios.Actor.ActorLinker.IsHostCamp()`
- `Kyrios.Actor.ActorLinker.IsHostPlayer()`
- `Kyrios.Actor.ActorLinker.get_bVisible()`
- `Kyrios.Actor.ValueLinkerComponent.get_actorHp()`
- `Kyrios.Actor.ValueLinkerComponent.get_actorHpTotal()`
- `Assets.Scripts.GameLogic.SkillControlIndicator.GetUseSkillDirection(bool)`
- `Assets.Scripts.GameSystem.CSkillButtonManager.UpdateLogic(int)`
- `ActorLinker.ValueComponent`
- `ActorLinker.ObjLinker`
- `ActorLinker.isMoving`
- `ActorConfig.ConfigID`
- `CSkillButtonManager.m_currentSkillSlotType`
- `CSkillButtonManager.m_isCharging`

## Build

Create `local.properties` with the local SDK path, then run:

```bash
./gradlew assembleDebug
```

Or run native compilation directly:

```bash
$ANDROID_NDK_HOME/ndk-build \
  NDK_PROJECT_PATH=app/src/main \
  APP_BUILD_SCRIPT=app/src/main/jni/Android.mk \
  NDK_APPLICATION_MK=app/src/main/jni/Application.mk
```

The generated standalone APK verifies that the Java and native code compile and package correctly. The native hook becomes active only in a process that loads the target game's `libil2cpp.so`, as expected for an LGL integration.

## Removed unsafe legacy code

The supplied archive contained unconditional anti-cheat memory patches and a remote key loader that disabled TLS verification and accepted a library payload from a server. They are not included in this build. The APK requests only the overlay permission and contains only an ARM64 native library.
