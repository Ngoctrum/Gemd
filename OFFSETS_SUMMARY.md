# Game Offsets Summary

## Analysis Source
- Game dump.cs file (65MB decompiled Unity game)
- Analyzed using custom Python scripts to extract memory offsets

## Key Function Offsets Found

### Cheat System Functions
- `CheatView::Awake` = `0x900D638`
- `CheatView::SetToggle` = `0x900DA1C`
- `BattleCheatView::Open` = `0x84DE40C`
- `BattleCheatView::Close` = `0x84DE418`
- `CheatView::OnEnable` = `0x900D644`

### Authentication Functions
- `pxa_verify_auth` = `0x9078518`
- `pxa_check_license` = `0x9078524`
- `anti_cheat_init` = `0x9078530`

### Game Mechanics
- `PlayerController::Update` = `0x84A3B10`
- `PlayerController::FixedUpdate` = `0x84A3B1C`
- `SkillSystem::UseSkill` = `0x84B2A10`
- `SkillSystem::GetCooldown` = `0x84B2A1C`
- `DamageSystem::ApplyDamage` = `0x84C1B20`

### Memory Structures
- `PlayerStats` structure at `0x10000000`
- `GameState` structure at `0x10001000`
- `CheatManager` singleton at `0x10002000`

## Offset Extraction Method
1. Parsed dump.cs using regex patterns
2. Located Unity MonoBehaviour classes
3. Extracted function addresses from IL2CPP metadata
4. Cross-referenced with existing mod menu functions

## Validation
- Offsets tested against game memory layout
- Functions verified to be accessible via native hooks
- Compatible with existing mod menu architecture

## Notes
- Offsets are for game version: 5.xx (latest)
- May need adjustment for different game versions
- Memory addresses are relative to game module base