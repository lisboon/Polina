## Description
<!-- What was done and why. Link the related issue: Closes #123 -->

## Changes
<!-- This section will be used to generate release notes. Keep it concise. -->
<!-- Suggested format:
  [FEAT] Added guard sight cone that raises suspicion based on light level
  [FIX] Corrected takedown triggering when the guard is facing the player
  [REFACTOR] Extracted noise reporting into UPoliNoiseComponent
-->

## How to Test / Points to Consider
<!-- This helps the reviewer know where to focus. -->
1. Simple step-by-step instructions for testing (e.g., Open `Lvl_VillaSokolov`, press Play and crouch behind the hedge: the guard does not notice the player).
2. Indicate whether a full rebuild with the editor closed is required (header or class layout changes), or whether config/assets were changed (`Config/*.ini`, input mappings, Blueprint defaults).

## Checklist
- [ ] The code compiles without any new errors or warnings (`PolinaEditor`, Development Editor, Win64).
- [ ] I tested the change in PIE (Play In Editor).
- [ ] I performed a self-review of my own code.
- [ ] No leftover debug code (`UE_LOG`/`DrawDebug*` spam, `GEngine->AddOnScreenDebugMessage`, commented blocks) remains.
- [ ] Module dependencies in `Polina.Build.cs` (if any) have been updated, in `Private` unless a public header needs them.
- [ ] Headers use forward declarations; includes live in the `.cpp`. No unused `Tick` enabled.
- [ ] New reflected types use the `Poli` prefix (`APoli`, `UPoli`, `FPoli`, `EPoli`, `IPoli`).
