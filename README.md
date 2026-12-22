<h1 align="center">INHERITANCE</h1>
<p align="center">Third-person stealth-action framework in C++ for Unreal Engine 5.</p>

<p align="center">
  <img src="https://img.shields.io/badge/Unreal_Engine-5.9-black?style=for-the-badge&logo=unrealengine" />
  <img src="https://img.shields.io/badge/C++-Gameplay-blue?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/Platform-Win64-lightgrey?style=for-the-badge&logo=windows" />
  <img src="https://img.shields.io/badge/Status-Paused-orange?style=for-the-badge" />
</p>

---

## Summary

- [About](#about)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Cloning the Project](#cloning-the-project)
  - [Building](#building)
  - [Running](#running)
- [Controls](#controls)
- [Console Commands](#console-commands)
- [Project Structure](#project-structure)
- [Interaction System](#interaction-system)
- [Milestones](#milestones)
- [Decisions](#decisions)

---

## About

INHERITANCE is a mafia stealth-action game about Polina Contarini Ricci. This repository holds its gameplay framework, written in C++ with Blueprints only for data and assets. The project and module are named `Polina`, and every reflected class uses the `Poli` prefix (`APoliCharacter`, `UPoliInteractionComponent`, `IPoliInteractable`).

Development is paused after milestone M1. Movement and the interaction system are complete and tested; crouching, noise and hold-to-interact were not started.

---

## Getting Started

### Prerequisites

- Unreal Engine 5.9 (Epic Games Launcher)
- Visual Studio with the components in `.vsconfig` (Visual Studio Installer → More → Import configuration)
- Git LFS

---

### Cloning the Project

```bash
git lfs install
git clone https://github.com/lisboon/Polina.git
cd Polina
```

---

### Building

Close the editor and build the editor target:

```powershell
& "<UE_5.9>\Engine\Build\BatchFiles\Build.bat" PolinaEditor Win64 Development "-Project=<path>\Polina.uproject" -WaitMutex
```

Or right-click `Polina.uproject` → **Generate Visual Studio project files**, open `Polina.sln` and build `Development Editor | Win64`.

New classes and header changes need a full build with the editor closed. Live Coding only covers changes inside function bodies.

---

### Running

Open `Polina.uproject`. The editor starts on `Lvl_Test`, which has the player start, a light and a light switch wired to it. Press **Play**.

---

## Controls

| Key        | Action                                       |
| ---------- | -------------------------------------------- |
| W A S D    | Move, relative to the camera                 |
| Mouse      | Orbit the camera                             |
| Left Shift | Sprint while held                            |
| Space      | Jump; holding it jumps higher                |
| E          | Interact with the focused object             |

---

## Console Commands

| Command                          | What it does                                                          |
| -------------------------------- | --------------------------------------------------------------------- |
| `Polina.Interaction.DebugDraw 1` | Draws the reach sphere (green) and the focused interactable (blue)    |

Debug commands are cheats and are compiled out of shipping builds.

---

## Project Structure

```
Source/Polina/
├── Public/ and Private/
│   ├── Core/          game mode and collision channel names
│   ├── Player/        character (movement, input) and player controller (input context, UI)
│   ├── Interaction/   interactable interface, interaction component and prompt widget
│   └── World/         level objects, such as the light switch

Content/_Game/
├── Core/              BP_GameMode
├── Input/             IMC_DefaultPlayer and the input actions
├── Interaction/       WBP_InteractionPrompt
├── Maps/              Lvl_Test
├── Player/            BP_PlayerCharacter and BP_PlayerController
└── World/             BP_LightSwitch
```

C++ owns the behavior; each Blueprint only sets data (meshes, input assets, text, widget classes). Fab and Marketplace content stays out of the repository.

---

## Interaction System

The player picks, the object describes.

```
UPoliInteractionComponent (on the character, every frame)
├── overlap sphere around the pawn on the Interaction channel   → reach (2 m)
├── view cone from the player camera                            → what is on screen
├── line of sight from the camera on Visibility                 → nothing in between
└── OnFocusChanged ──► APoliPlayerController ──► UPoliInteractionPromptWidget
                                                   └── [E] APAGAR above the target

IPoliInteractable (on the object)
├── CanInteract(Pawn)
├── Interact(Pawn)
└── GetInteractionText(Pawn)   → FText from the asset, so it can be localized
```

A new interactable implements `IPoliInteractable` and blocks the `Interaction` trace channel. The component, the controller and the widget need no changes:

```cpp
UCLASS()
class POLINA_API APoliDoor : public AActor, public IPoliInteractable
{
	GENERATED_BODY()

public:

	virtual bool CanInteract(const APawn* InstigatorPawn) const override;

	virtual void Interact(APawn* InstigatorPawn) override;

	virtual FText GetInteractionText(const APawn* InstigatorPawn) const override;
};
```

---

## Milestones

| Milestone       | Scope                                                                 | Status                                                     |
| --------------- | --------------------------------------------------------------------- | ---------------------------------------------------------- |
| **M0 Foundation** | Repository, Git LFS, `.gitignore`, PR template                        | Done                                                       |
| **M1 Polina**     | Walk, sprint, crouch, noise, interaction                              | Movement, interaction and prompt done; crouch, noise and hold-to-interact pending |
| **M2 Guard**      | Neutral → Suspicious → Alert → Search, sight cone, guards warning each other | Planned                                                    |
| **M3 Stealth**    | Lethal and non-lethal takedowns, hiding spots, distractions, cover   | Planned                                                    |
| **M4 Mission**    | Reach the target, a choice, two endings, checkpoints, failure        | Planned                                                    |
| **M5 Loud**       | Pistol, aiming, damage, alternate route, guards in combat            | Planned                                                    |

---

## Decisions

- **Focus starts at the camera, reach starts at the body.** The view cone and the line of sight come from `GetPlayerViewPoint`, so whatever is in the middle of the screen can be focused from any camera height; the overlap sphere stays on the pawn, so nothing out of arm's reach is offered. Same split as `AGameplayAbilityTargetActor_Trace::AimWithPlayerController` in the engine.
- **The prompt listens, it does not poll.** The component broadcasts `OnFocusChanged` only when the focused actor changes, and the controller hands it to a single prompt widget, created for the local player.
- **Interaction words live in assets.** `GetInteractionText` returns `FText` properties set on each Blueprint ("Acender" / "Apagar"), so translations go through the Localization Dashboard instead of the code.
- **The interactable receives the instigating pawn.** Guards will use the same objects as the player (turning a light back on, opening a door) without a second interface.
- **Keyboard and mouse only.** Gamepad support was left out of M1 to keep the input layer small.
