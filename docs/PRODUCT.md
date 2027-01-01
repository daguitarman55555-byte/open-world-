# Product specification

## Player experience
The player walks into a recognizable city, travels, enters buildings, observes residents going to work, buys or customizes property, runs a business, uses transit and sees neighborhoods change across saved sessions. Systems should interact rather than depend on a fixed storyline. A functional implementation is more important than art fidelity until P10.

## Requirements and acceptance
| ID | Requirement | Initial acceptance | Long-term acceptance |
|---|---|---|---|
| G01 | NYC geography | Import and align one licensed neighborhood | All five boroughs, licensed dataset coverage report, recognizable landmarks |
| G02 | Scale | Physical meters and 1:1 controls | Selective compression only if documented and approved |
| G03 | Building access | Enter/exit 20 varied graybox buildings | Every modeled non-placeholder building has a safe enterable or represented interior; exceptions explicitly tracked |
| G04 | Interiors | Repeatable per-building layout, valid doors/stairs | Diverse room uses, furnishings, accessibility checks and persistent changes |
| G05 | Transit | Walk, ordinary drive, board transit | Roads, cycling, bus, subway, commuter rail, ferries, optional air travel |
| G06 | Time | 60 real minutes/game day configurable | Seasonal daylight, schedules and save-resume consistency; tune vs playtest |
| G07 | Residents | Stable identity and deterministic routine | Important people have individual memory, preferences, jobs, relationships, durable schedules |
| G08 | Reputation | Six-axis model, individual and public reactions | Tunable axes, meaningful effects, explanations and fairness checks |
| G09 | Structural state | Material state and generic repairs | Durable local damage, repair appointments, visible construction stages, stable physics |
| G10 | Economy | Shop, salary, ownership, reconciled ledger | Jobs, businesses, fictional stock market, property, vehicles and simulated services |
| G11 | Customization | Preset plot layout and colors | Avatar, furniture, vehicles, plot-limited presets, reversible edits |
| G12 | Encounters | Seeded civic event catalog | Composable events with cooldown, outcomes, meaningful variety; no claim of literal infinity |
| G13 | Optional needs | Mild stamina/recovery changes | Configurable low-impact sleep, food/drink, no mandatory blocking |
| G14 | Graphics | Functional graybox | Physically based materials, realistic models, ray tracing, scalable quality |
| G15 | Performance | Telemetry on repeatable scenes | 4K output/extreme/60 FPS target on RTX 5080, measured honestly |
| G16 | Modding | Versioned registry design | Sample mods, compatibility checks, sandbox, public SDK |
| G17 | Persistence | Save/load test with player and interior | World changes survive unload and saves; old saves restore earlier snapshot |

## Content boundaries
Original life simulator; no leaked assets/code, exact copy of a proprietary game, private floor plans or real-world targeted crime content. Fictional adversity/civic events may be abstract with non-operational outcomes. No realistic robbery, hijacking, weapon handling, evasion, or tactical planning. No gambling or actual financial transactions. Real-world venue data serves navigation and ordinary city life, not targeting.

## Non-goals before initial release
Multiplayer, authored main story, exact replicas of every interior, unbounded world detail, guaranteed security of arbitrary third-party mods, native 4K performance claims without benchmarks. Do not conflate a 1:1 exterior map with complete building-data coverage.

## User experience
Inputs: keyboard/mouse and later controller. Provide remapping, subtitles, adjustable camera motion, reduced flashes, readable map, non-color-only indicators, optional travel shortcuts and accessible interaction prompts. UI must distinguish save state and fictional finances. Use a neutral temporary visual style; later art direction must be original.
