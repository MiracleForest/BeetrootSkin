# BeetrootSkin

<img src="docs/logo.png" alt="" width="128" align="right">

English | [简体中文](README.zh-CN.md)

[![Release](https://img.shields.io/github/v/release/MiracleForest/BeetrootSkin)](https://github.com/MiracleForest/BeetrootSkin/releases)
[![License](https://img.shields.io/github/license/MiracleForest/BeetrootSkin)](COPYING.LESSER)

Know exactly what your food is worth. BeetrootSkin gives Minecraft Bedrock food values in tooltips, a preview of what eating will restore, and the hidden saturation and exhaustion made visible on your HUD.

<p align="center"><img src="docs/showcase/hud-preview.webp" alt="Holding cooked beef: the shanks and hearts it would restore flash on the HUD" width="720"></p>

## Features

- **Food values in tooltips.** Hover any food to see the shanks and saturation it gives. Rotten flesh, raw chicken and other risky foods get the green "bad food" icons.
- **See what a bite will do.** Hold food and the hunger bar flashes the shanks and saturation it would add; the hearts flash the health you would get back, golden apples included.
- **Saturation you can see.** Golden outlines over your shanks show how much saturation is left before hunger starts to drop.
- **Exhaustion you can see.** A checkered strip behind the shanks grows as you sprint, jump and fight; when it is full, the next bit of saturation or hunger is used.
- **Exact numbers on demand.** Press `F6` for a line with your precise hunger, saturation and exhaustion.

<p align="center"><img src="docs/showcase/tooltips.webp" alt="Tooltips of several foods with their shanks and saturation" width="720"></p>

Works in single-player, in LAN worlds and on servers. Installing the mod on the server is optional.

## Install

You need Minecraft Bedrock Edition for Windows (x64) with LeviLamina, for example set up with [LeviLauncher](https://github.com/LiteLDev/LeviLauncher). A BeetrootSkin release is built against each LeviLamina line it supports, and you pick the one that matches your game:

| Minecraft | LeviLamina | Variant | Download |
| --- | --- | --- | --- |
| 1.26.60 | 26.60.14 or later in 26.60.x | `26_60`, and the default | `beetrootskin-client-win-x64-ll26.60.zip` |
| 1.26.51 | 26.51.x | `26_51` | `beetrootskin-client-win-x64-ll26.51.zip` |

In LeviLauncher, install BeetrootSkin from the **LeviMC Mods** page; it offers the variants above, and the default is the newest line.

Or download the ZIP for your line from the [latest release](https://github.com/MiracleForest/BeetrootSkin/releases/latest) and unzip it into a `BeetrootSkin` folder inside the game's `mods/` folder, so that `mods/BeetrootSkin/manifest.json` exists.

### Optional dedicated server component (1.26.60)

On Windows x64 BDS with LeviLamina 26.60.14 or newer in the same line, extract `beetrootskin-server-win-x64-ll26.60.zip` to `mods/BeetrootSkinServer/` and restart. For releases including the server build, you can also run `lip install github.com/MiracleForest/BeetrootSkin` in the server directory. Use LeviLauncher for client installs.

Players without the mod can still join. Compatible clients show `(BDS)` on the F6 line when receiving server saturation, exhaustion and the natural regeneration rule. If the component is absent, incompatible or stops sending, the HUD uses Bedrock's normal client values `(client)`. Single-player and LAN hosts still use the integrated server. 1.26.51 remains client-only.

## How to use

Nothing to set up: start a survival or adventure world.

| To see | Do this |
| --- | --- |
| What a food restores | Hover it in any inventory or chest |
| What eating it would do right now | Hold it (main hand or offhand) |
| Your saturation and exhaustion | Just look at the hunger bar |
| Exact hunger, saturation and exhaustion | Press `F6` (remap it in *Settings → Keyboard & Mouse*) |

## Settings

Everything is on by default. To change it, edit `mods/BeetrootSkin/config/config.json`; changes apply within a second, even while you play.

| Option | Default | What it does |
| --- | --- | --- |
| `showFoodValuesInTooltipAlways` | `true` | Set to `false` to show food values only while you hold `Shift`. |
| `showFoodValuesInTooltip` | `true` | Food values in tooltips while `Shift` is held. |
| `showFoodValuesHudOverlay` | `true` | Flash the hunger and saturation the held food would restore. |
| `showFoodValuesHudOverlayWhenOffhand` | `true` | Also preview food in your offhand. |
| `showFoodHealthHudOverlay` | `true` | Flash the health the held food would restore. |
| `showSaturationHudOverlay` | `true` | Golden saturation outlines on the hunger bar. |
| `showFoodExhaustionHudUnderlay` | `true` | The exhaustion strip behind the shanks. |
| `showVanillaAnimationsOverlay` | `true` | Let the overlays shake along with the hunger bar. |
| `maxHudOverlayFlashAlpha` | `0.65` | How strong the flashing previews get, from `0` to `1`. |
| `showFoodDebugInfo` | `false` | The exact-numbers line (what `F6` toggles). |

Bedrock heals differently from Java (a steady regeneration while hunger is 18 or more), so the health preview follows Bedrock's rules and can differ from Java Edition.

## More

More screenshots and videos: https://levimc.org/mods/github.com/MiracleForest/BeetrootSkin/?tab=gallery

Building it yourself or writing a mod against it? See [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[LGPL-3.0-or-later](COPYING.LESSER) © MiracleForest. The HUD and tooltip icons are third-party, released under the Unlicense; see [NOTICE](assets/textures/NOTICE) for third-party notices. Not affiliated with Mojang Studios or Microsoft.
