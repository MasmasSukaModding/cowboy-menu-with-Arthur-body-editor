# Morgan'sMenu

**Morgan'sMenu** is a GoldHEN plugin mod menu for **Red Dead Redemption 2 on PS4**. It is based on the Cowboy Menu project, with an additional experimental feature: **Body Arthur Editor**.

> [!WARNING]
> **Body Arthur Editor is EXPERIMENTAL.** Its body-shape and scale adjustments may behave unpredictably. Results can vary in-game, and visual glitches, unexpected character proportions, or instability may occur. Use this feature at your own risk.

## Opening the Menu

Press **D-pad Right + Square** to open or close Morgan'sMenu.

## Controls

While the menu is open:

| Button | Function |
|---|---|
| D-pad Up / Down | Move through menu entries |
| D-pad Left / Right | Change a selected value |
| X | Select, toggle, or cycle an option |
| O | Go back or close the menu |

Some options require selecting an entry and then choosing an apply/action option.

## Features

Morgan'sMenu includes the original menu features from its Cowboy Menu base, along with Body Arthur Editor.

### Player
- God Mode
- Never Wanted
- Super Run
- Super Swim
- Super Jump
- Invisibility
- Slow Motion
- Unlimited Stamina
- Unlimited Deadeye
- Player Ignore
- Self Kill
- Honor adjustment
- Outfit options
- Clean Player
- Remove Satchel

### Weapon
- Give All Weapons
- Fill Ammo
- Equip Semi-Auto Weapons
- Equip Best Weapons
- Enable / Disable Dual Wield
- Take All Weapons
- Max Upgrade All Weapons
- Infinite Ammo
- One Hit Kill
- Teleport Gun
- Rapid Fire *(experimental)*
- Perfect Accuracy *(experimental)*
- Explosive Bullets *(experimental)*

### Horse
- Unlimited Stamina
- God Mode
- Invisibility
- Super Run
- Max Bonding Level
- Upgrade Saddle & Tack

### Body Arthur Editor — EXPERIMENTAL

Body Arthur Editor lets you experiment with Arthur's body proportions using adjustable values.

Editable areas:
- Leher(Neck) 
- Baju(Shoulders) 
- Dada(Chest) 
- Lengan Atas(Upper Arms) 
- Lengan Bawah(Forearms) 
- Pinggang(Waist) 
- Panggil(Hips) 
- Paha(Thighs)
- Betis(Calves) 
- Overall body scale

Choose a body-part value, then select **Terapkan (Apply)** to apply the changes. Select **Reset** to return the editor values to their defaults and apply them.

**Important notes:**
- The editor is experimental and has not been confirmed to work perfectly in every situation.
- Changes may not look as expected or may cause visual issues.
- The editor's values are runtime adjustments; this project does not currently document a save/persistence feature for Body Arthur Editor.
- Make a backup of important game data before testing mods.

## Compatibility

The base project targets:

- **Platform:** PlayStation 4
- **Game:** Red Dead Redemption 2
- **Title ID:** `CUSA08519`
- **Game version:** `1.32`
- **Environment:** GoldHEN with Plugin Loader enabled

The plugin checks the game Title ID and version before installing its hook. Other regions or game versions are not confirmed compatible.

## Installation

1. Make sure GoldHEN is installed and the **Plugin Loader** is enabled.
2. Copy the built plugin file into:
   `/data/GoldHEN/plugins/`
3. Add the plugin entry under `[CUSA08519]` in:
   `/data/GoldHEN/plugins.ini`
4. Start Red Dead Redemption 2.

## Credits

- **Morgan'sMenu** — custom mod-menu name and Body Arthur Editor addition.
- **Cowboy Menu** — base project used for the menu framework and original features.

Please retain the original base project's license and attribution when redistributing or modifying its code.