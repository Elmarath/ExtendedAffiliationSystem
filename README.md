# Extended Affiliation System

A modular, data-oriented affiliation system for Unreal Engine. It decides who is on whose side in your game.

Every faction or team is a data asset, an **Affiliation Group**. Each group decides how it sees the other groups: **Friendly**, **Neutral** or **Hostile**. Any actor can join a group, and any Blueprint can ask *"how does this actor see that one?"*. It is made for Blueprint-only projects and works in single player and multiplayer.

📖 **Documentation:** [elmarath.com/docs/extended-affiliation-system](https://elmarath.com/docs/extended-affiliation-system)
💬 **Support:** [Discord](https://discord.gg/mUm4hYvG3x)

## Features

- **No hard-coded teams.** Factions and their relationships are assets that designers can edit.
- **Ready-made rules.** Decide relationships by Gameplay Tag, by a list of groups or by "same team", or write your own rule in Blueprint.
- **Multiplayer.** Groups are set by the server and replicated to every player.
- **Change sides at runtime.** A bribed guard, a mind-controlled monster, a player switching teams.
- **Affiliation Preview.** Every group asset shows how it and every other group see each other, before you press Play.
- **Debug view.** One console command shows every actor's group above its head.
- **AI Perception ready.** The group member component is also an AI Perception stimuli source.

## Requirements

- Unreal Engine 5 (developed with 5.9)
- The **Modular Gameplay** plugin, which is enabled automatically
- Engine modules it uses: `AIModule`, `GameplayTags`

## Installation

1. Install the plugin from Fab, or copy this folder into your project as `Plugins/ExtendedAffiliationSystem`.
2. Enable **Extended Affiliation System** in *Edit → Plugins* and restart the editor.
3. When installing from source, the plugin has to be compiled: regenerate the project files and build the project from your IDE.

## Quick Start

1. **Create groups:** *Content Browser → right click → Miscellaneous → Data Asset → Affiliation Group Data*, one per faction or team.
2. **Pick a decider** for each group: *By Gameplay Tag*, *By Explicit Reference*, *By Same Team*, *Static* or *Universal (Both Ways)*.
3. **Put actors in groups:** add the *Stimuli Source Affiliation Group Member* component to an actor. For players and AI, add a *Group Member Manager On Possessed Pawn* to the controller instead.
4. **Ask questions** from any Blueprint with the *Extended Affiliation Helper* nodes, for example to get the attitude between two actors or to filter actors down to enemies.
5. **Debug** in game with `AffiliationSystem.EnableDebugMode 1`.

See the [documentation](https://elmarath.com/docs/extended-affiliation-system) for the full setup, multiplayer teams, custom deciders and the reference.

## Plugin Structure

| Module | Type | Contents |
| --- | --- | --- |
| `ExtendedAffiliationSystem` | Runtime | Group data assets, deciders, metadata, components, the actor interface, Blueprint helper nodes and the debug view |
| `ExtendedAffiliationSystemEditor` | Editor | The Affiliation Preview and the group asset's details customization |

## License

Released under the [MIT License](LICENSE).

## Author

Made by [Elmarath](https://elmarath.com/).
