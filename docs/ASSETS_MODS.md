# Assets, art and modding

## Two-stage visual workflow
P1–P9: original low-poly geometric blocks, flat colors, proxy collision, minimal UI, simple material tags and debug views. Use placeholders with stable semantic IDs so geometry/materials can be swapped without altering persistent objects or save compatibility. Performance telemetry during graybox is baseline only, not final art quality.

P10: separate dedicated art effort. Define architectural vocabulary by zone, varied facade/window/roof detail, PBR material sets, LODs, weathering, street furniture, plausible interiors, lighting, ray traced effects, vehicles, resident animation and audio. Use original or explicitly licensed assets. Verify texture scale and tiling, anti-repetition, silhouette from street level, collisions, door interaction and graphics cost. Keep source vs generated assets separate; no asset is added just because it appears realistic.

## Provenance
Manifest fields: asset ID, type, author/source URL, version/date, checksum, license and attribution, distribution restrictions, modifications, approved status, runtime sizes and LODs. Keep dataset and code license records separately. Do not commit leaked game materials, ripped designs, protected photos/textures without rights, private plans, large source archives or credentials. Source review required before redistribution. Public repo isn't a license; project license requires owner decision.

## Mods
Design data-first mod packages with ID/version, engine compatibility, dependencies, declared permissions, schemas and asset manifest. Stable registration APIs; no arbitrary native binary execution by default. Script sandbox with bounded CPU/memory and no default filesystem/network/secret access; handle malformed packages, duplicate IDs, incompatible saves, dependency cycles and missing content. Separate vanilla and modded saves; show clear compatibility errors and fallback when safe. Developer mode can provide inspectable scripted tools without claiming complete security. Mod support is extensibility, not a license to copy proprietary materials or add operational dangerous content. Document install/remove, sample cosmetic/interior variants, schema migration and issue reporting.
