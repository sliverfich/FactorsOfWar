# Project Roadmap

## Overview
Factors of War will be a tactical, open-world persistent, war strategy sandbox that blends survival, farming, crafting weapons and armor, building forts, commanding small posses, trading with NPCs and other players, managing alliances, raiding other forts, and pvp. Available on PC only.

### Principle Qualities
Single Player and Multiplayer - COD

Blocky Mesh Graphics - Slightly worse than Fortnite rock/ Sea of thieves

Basic lighting visuals

No one is too OP

Endless strategies to win

Creative, Strategy, Reflexes, Politics, Exploration, Building

No micromanaging or grinding

### Balance needed
Player permanence vs Permadeath
Group Balance vs Megaclans
Faction identity vs player freedom
Player skills vs stats

### PILLARS OF PLAY
Scout, Build, Fight, Trade

### Setting
Time: 1400-1500s
Place: Europesque

Between medieval and renaissance
End of feudalism, Becoming early modern
Grounded Realistic Physics
Coat of Arms and European accents
Metal and wood weapons like Swords, Axes, Bows, Spears, Crossbows, Primitive Guns

Realistic - Kingdom Come:Deliverance
No magic, but larger than life feats are possible(dodging arrows, 1v3) - Assassins Creed

### Controls
Mainly First Person + Third Person option + Map Overview - Skyrim, RDR2, GTA V, World of Tanks
Smooth, responsive - apex legends/minecraft
Jog, Sprint - Minecrcaft, Skyrim
Climbing, Ducking, Crawling - Apex Legends/ COD
Jump kill - Assassins Creed
No aim close to wall - RDR2, GTA, Rainbow six
Stamina and weight matter - Knife vs Axe, Armor or no armor

### Multiplayer Security
Strict hit verification server side
Anti cheat monitoring on swing timings, movement hacks, recoil manipulation
Encrypted netcode for server-authoritative combat calculations.
Secure Economy, Multiplayer Integrity
Anti-glitch build placement: no floating towers, exploit-proof walls.
Build height limit is 3 stories
Resource gathering caps to prevent infinite stockpiling
Decay system for abandoned structures to clean the world
Cost scaling to discourage massive impossible forts

No griefing, zergs, Permadeath, Too many factions

Small resource list, Simple recipes, Important material scarcity
Limited camp sizes, Geographic scarcity, Item durability, Food consumption
Scheduled raids, Trade convoys, Dynamic world events

### Engine
Rendering - OpenGL + GLEW + GLFW + GLM
Input - Custom
Networking - ENet
Physics - Bullet Physics
Audio - OpenAL Soft
Scene Management and ECS - Custom
Asset loading, Scene Graph, 3D models - Assimp
Images - stb_image

## World
Open World Persistent - security needs to be high - Total war/ Minecraft server
Open-world and creative and permanent - Minecraft

### PVP
Territory is earned not assigned
Start small 20 - 50 players
No hard lines, zones or borders. Soft borders. Logistical borders.
Forts, Camps, Armies, Farms, Roads are natural borders.

Combine matches and open world
Players roam, build, trade, farm, form factions at any time.
Key battles trigger matches, siege scheduled. Outcome affects world.
Keep world open, no offlining, fair fights, anti grief and anti zerg
Open world for scouting, skirmishes, resource raids, ambushes, politics.
Giant clans cant beat small ones
Persistent living world with match based warfare layered on top.

Gather resources: Wood, Stone, Iron, Food - 20-40 mins
Crafting, Trade, Recruit AI soldiers/mercenaries, Fortify defenses, Upgrade gear
Political talks: alliances, intel, planning raids
Development Phase: 20-30mins: Build Forts walls towers gates, Train soldiers, Organize armies, scout, prepare siege machine.
Conflict Phase: 45-90 mins: Launch raids or fight in scheduled battles, Small skirmishes, border patrols, Siege engines, ladders, battering rams, Defend base.
Victory loot resources, territory, prestige.
Skilled PVP with army management
Cooldown phase 15-20 mins: Return to base, Heal, repair, restock, Split loot with faction, negotiate ceasefire, form alliances, set up next raid.
Keep sense of long term progression even on short plays
Casual players rewarded, Hardcore players build dominance, Player decisions matter every session.
Weekly major battles, Seasons or campaigns with world shifts or resets, Evolving world events.

Weather, Time
Survival aspect?

### Biomes
Terrain has elevation, hills, rivers, forests. Players farm on land they clear and claim.
No underground mining, resource deposit nodes instead probably.

Plains - Green - Earth - Wood
Mountain - White - Air - Metal
Coast - Blue - Water - Food
Desert - Red - Fire - Plants

### Resources
Potatoes, Meat - Feeding armies, Fort upkeep, NPC recruitment
Wood, Stone - Forts, Tools, Siege machines
Leather - Light Armor, Horses, Crafting
Coal - Making Food, Smelting Iron
Iron - Weapons, Armor, Advanced siege machines
Gold - Trade, Taxes, Faction/Camp upkeep, Bribes

Not every region has all resources
Armies consume food
4 biomes, 1 iron, 1 coal, 1 leather, 1 wood

### Building
Cities and Fort design - Clash of Clans
Permanently make changes to the world like minecraft
Will be a huge part of it. Don't forget to make building important!
Camps have logistical needs. Closer to faction center makes it stronger.

Gather resources like wood, stone, iron to build with.
Place Walls, Tower, Gate, Trench, Barricade, Spike trap
Design your fort like Fortnite/Rust/Minecraft
No template bases
Logistics matter supply chains, mining outposts, trade routes

Forts could have Vault rooms/treasuries, Command centers for respawn or fast travel,
Supply depots

### Destruction
Wood structures destroyed by axes and fire torches
Farms and fields by burning
Stone structures by picks and siege equipment
Armored gates and Towers by siege equipment

## Combat
Fast combat and accessibility - Fortnite

Classes to choose - warrior/infantry, archer/ranger, healer, scout

Knight, Noble, assassin,

Block and parry
Feints and Combos - Fakes and chained attacks for confusion
Stamina and Fatigue - blocking drains stamina
Armor penetration - blunt, slash, pierce
Injury zones - Head, limbs, bleeding, crippling
Movement and Dodging - Sidesteps, Tactical retreats, no endless dodging
Punish spamming

### Weapons
Wear out and break

| Weapon | Type | Damage | Range | Speed |
| --- | --- | --- | --- | --- |

| Type   | Stab  | Split    | Smash     | Special    |
| ------ | ----- | -------- | --------- | ---------- |
| Melee  | Sword | Halberd  | Mace      | Catchpole  |
| Thrown | Spear | Axe      | Rock      | Firepot    |
| Shot   | Bow   | Crossbow | Sling     | Handcannon |
| Siege  | Ram   | Ballista | Trebuchet | Ladder     |

Siege:
- Require building and resources
- Can be destroyed
- 1, 2, 3 Soldiers + Commander to operate

Shields
Buckler - Small
Kite - Medium
Tower - Large


### Armor
Wears out and breaks

| Type    | Slash | Stab | Split | Smash |
| ------- | ----- | ---- | ----- | ----- |
| Cloth   | 30%   | 10%  | 20%   | 30%   |
| Leather | 50%   | 30%  | 30%   | 20%   |
| Chain   | 80%   | 50%  | 50%   | 20%   |
| Plate   | 90%   | 80%  | 70%   | 40%   |

### Raiding
Fort raiding/defense and building - State of Decay/Battlefield sandbags/Minecraft
Destructible Environment
Occupation vs Full ownership
Raise a flag after defeating enemies to control area?

Recon and scouting

Window of time to fight, war declaration
Battle scales based on who shows up.
Other players and factions can show up to help. Alliances encouraged.
Solo players can show up as mercenaries.
AI defensive soldiers
Hybrid scheduling, Scaled participation, Mercenary system
Fire arrows ignite fields,
Siege ladders breach walls

Battering ram for doors
Fire burns wood and earth
Siege weapons destroy any structure

Loot is what you steal like minecraft
Total destruction shouldnt be easy
Open ended but focused on certain buildings

Declaration phase - Notify, Fortify
Pre Raid - Siege camp built
Raid - Breach, Disable, Loot, Control
Combat - Melee, Ranged duels, Squad based, Fires
Victory Conditions - Enemies killed or retreated, then flag raise
Victory condition - Loot some and flee
Need to decide how the match works and how much is open world

Build Forts, Resource Outposts, Station Armies, Control Roads

### Armies
Good AI army/soldiers - Apex Legends, Total War
Players command squads of ai soldiers. <27 soldiers/mercenaries
Control armies through War Map Interface
Soldiers - loyal, longterm, trained through camp or family
Mercenaries - paid, temporary, skills vary
Commands - Simple like Hold(shield wall), Advance, Retreat (Flank is player strategy)
Formations - Simple line, column, circle
Promotes tactics like shield wall, archers on battlements, Siege weapon placement, Chokepoint defense.
Fight automatically or on command
They are context aware(archer vs wall)
Armies can follow or detach for missions
-Patrol roads, Guard locations, Escort NPC or players, Raid enemies, Join any fight/siege, Send messages
Army qualities depend on camp, bloodline, faction, resources.
Army can have morale and loyalty
-victory, defeat, deaths, lack of supplies, no payment
Can give command to friendly players, second in command
Encourages teamwork, politics, betrayal, rank structure

| | Mercenary | Retinue |
| --- | --- | --- |
| | Sellsword | Footman |
| | Skirmisher | Squire |
| | Veteran | Knight |
| | Champion | Constable |

Skirmish - 5v5 - 4 NPCs per player ( 1 Soldier )
Raid - 10v10 - 13 NPCs per player ( 1 Knight )
Siege - 20v20 - 40 NPCs per player ( 1 Marshal )

Infantry - Sword, Shield, Spears
Archers - Bow, Crossbow
Cavalry - Sword or Bow Knights
Siege - Trebuchet, Ram
Supply - Oxen, Wagons

### Defense
Oil Traps, Ballista, Reinforced Gates, Moats, Kill zones

## Economy
Travel Caravans - Last Frontier
Factions economy - Minecraft
Treasure and CO-OP - Sea of Thieves
Player driven
Farming, Mining, Blacksmithing, Trading, Crafting
Siege weapons, supply lines, castle building
Skill, politics, and preparation
Villagers pay taxes in gold or resources

Black market
Smuggling between factions
Espionage and Corruption

Caravans can hire NPC or player escorts
Caravans can be raided during transit

Wood, Stone - Forts, Tools, Siege machines
Iron, Steel(or other) - Weapons, Armor, Advanced siege machines
Potatoes, Meat - Feeding armies, Fort upkeep, NPC recruitment
Leather - Light Armor, Horses, Crafting
Gold - Trade, Taxes, Faction/Camp upkeep, Bribes

Villages pay taxes per day maybe, enough to be worth it but no snowballing

### Crafting

### Trading
Camps have markets where players list offers
Prices based on player supply/demand
Bartering is possible
Internal trade contracts between Camps
Factions can set tariffs or offer faction wide trade bonuses
Political tension between camps
Global Trade caravans
Trading should be more personal, not global auction house
Trade fuels war, escorts and maintenance important

Market stall inside safe areas like forts or farms
Minecraft like listing where you can choose to transact
Resource rich areas should become hubs naturally by players, not system

Merchant could be a role with unique abilities:
-Long distance contracts
-Bigger stalls
-Lower taxes

Black markets built outside safe areas
Smuggled items, Forbidden items, Interfaction trading

### Transport
| | Horse | Wagon |
| --- | --- | --- |
| Dirt | 
| Path |
| Road | 
| Drivers | 1 | 2 |

Sea of thieves on land- Physical loot, Wagon is main transport
No solo looters
More loot, slower wagon
Some loot heavier than others?
Different sized wagons? Horses?
Will be like cars, fast and mobile and carry your inventory and people
Can be escorted by retinue
Roads and bridges can be damaged
Tolls can be made for tax income

Weather, Treaties, Fairs, Bandits?
Logistics will be real time and important


## Factions
Four factions always at war, but can vote for ceasefire - Last Avatar

### Council
Meaningful, strategic co-op between factions, diminishing return, balance is mostly beneficial for all

### Camps
Need to balance voting, power struggles, internal ranks
Major powers of the world, Only join camps in your faction, Permanent
Faction leaders can be NPC or player
Declare War, Control regions, Set trade policy, Faction wide bonuses for holding territory
Leaders decided by prestige, land, forts, gold, votes
40% prestige, 40% resources controlled, 20% votes
Influence decays if not maintained
Influence should be useful like determining faction goals or making laws
Council should have roles
Council could be top 16 players


Combat Role:
Infantry - Strength
Archer - Stealth
Cavalry - Speed
Siege - Stamina

Economy Role:
Farmer - Resilience
Builder - Precision
Trader - Charisma
Apothecary - Intelligence

### Bloodline
Player profile, Legacy = Level
Current Character is just another heir in a bloodline and respawns as such. Has Glory instead
Bloodline is what levels up - Combat prowess, Political Status, Crafting expertise, Leadership opportunities, Cosmetic upgrades(banners, engravings, heraldry), Skill bonuses
Legacy affects diplomacy and influence.
Bloodline is part of a faction and can only join camps of that faction
Death is meaningful but not punishing
Inactivity slowly drains legacy?, capped so you dont lose everything

Legacy points earned from mainly war/combat, trade, and politics
Also earned from participation/success in sieges, defenses, duels, war efforts, achievements

Current character can level up individual Glory 4 times but resets when you die
Choose which ones to pass down
Some traits decay over generations

Permanent legacy and knowledge in bloodline instead

Maybe instead of level up -> buff, level up -> less debuff
With legacy less mistakes, misses, and debuffs. Get closer and closer to COD perfect aim.

Possible legacy benefits
-Tax bonus, Cheaper/more mercs, Faction influence, Titles, Weapon proficiency, Siege construction, Trade negotiation, leadership bonus, Voting weight, Banners, Formations are better

| Legacy | Glory |
| --- | --- |
| Permanent |

### Camps
Rank structure inside faction
Groups of up to 18 players inside the 4 factions
Own forts, Control local resources, Schedule raids
Can be overthrown internally if leader fails
Semi independent from faction
Player driven politics

Can Own:
Forts - Main capture point
Village - Generate taxes/resources
Watchtowers - Spot enemies
Mines, lumberyard, farms - Resource production

| Rank |
| --- |
| Leader |
| Officer |
| Member |
| Recruit |


## Politics
Structured political ladders give non-PVP players value

### NPCs
Locals might not support occupiers
    -Higher taxes create unrest
    -Too many failed raids
    -Encourage diplomacy vs brutality

