# Patina regression suite

Manual only. Never attach compilation to push, pull_request, schedule, or automatic merge events.
The workflow uses the selected checkout ref, not a hardcoded development branch; merge it with
the stabilized engine into main. GitHub requires workflow_dispatch definitions on the default
branch before manual dispatch is available. Until then run locally when explicitly requested.

From engine/: `make check TESTS="Patina"` for custom tests, or `make check` for upstream and Patina tests.
Both compile a native test ELF and execute it through headless mGBA. No gameplay ROM publication.
The demo scientists are intentionally excluded; their teams and presentation are manual playtesting.

Tests are contracts for intended behavior, not snapshots of implementation. A failure is evidence
to investigate, not permission to change expected behavior. Do not skip an assertion merely because
the current engine disagrees. Use controlled RNG and independent expected values. Keep the Patina
prefix on new tests. Existing upstream tests can intentionally conflict with Patina changes
(e.g. legacy Freeze); review and migrate those assertions before calling the full suite stable.

## Initial coverage (uncompiled)
- Acid rain immunity, Meteor Shower healing and both defenses, non-Cosmic controls.
- Insistent ally/opponent/self and switch-in announcement; Persistent duration.
- Magic Curse precedence, Magical Leaf Protect, Mystical Fire screen removal,
  Confuse Ray Disable, Magic Powder reset.
- Corrosive Terrain grounding and stat boosts, Corroded immunity and Contrary.
- Regional Beedrill and Familieon Mega transformation.

## Exhaustive type chart coverage
- `test/battle/patina/type_effectiveness.c` freezes the approved v1.2 modern chart independently of the live engine table.
- 46 parameterized battle setups (23 attack types, two modes) cover all 529 monotype and 5,819 unordered dual-type matchups per mode, including nonexistent species combinations. The test calls the shared battle calculation directly and asserts exact multipliers.
- Update the reference fixture only when a chart change is explicitly approved. Keep existing special-mechanic and battle-message tests.
- Compilation and execution remain manual.

## Remaining coverage to implement
- Exact weather damage/healing ratios, all type combinations, weather suppression, Weather Ball,
  Crystal sandstorm and Sound rain damage; Meteor Shower must not accumulate stat stages.
- Enchanted Terrain accuracy, secondary-effect exclusions and nonstacking; Spooky Terrain
  sleep damage and Ghost/Normal interaction; terrain healing, Rest and grounding modifiers.
- Freeze speed/action penalty and persistence; Frostbite and Corroded immunity matrix,
  Synchronize, held items, cure and switch behavior.
- Spell post-damage screen order and miss/protection cases; Ominous Wind independent rolls,
  Hex chance/status pool, Dazzling Gleam spread, Will-O-Wisp frostbite/accuracy, Magical Leaf
  positive versus negative SpDef, Magic Powder Substitute/type change, Curse ability protection,
  Destiny Bond original behavior and flag; Enchanted Terrain, Shield Dust, Sheer Force interactions.
- Insistent ability-driven field changes, suppression and expiry; Persistent duration items
  and switch-in setters, non-holder controls.
- Mega reversion on faint/end battle, incompatible items, shiny preservation and all regional forms.
- Custom abilities/items, Z moves, evolution, AI and static reference validation. Defeatist already has native upstream-location tests.
- Add a bug reproduction test for every confirmed mechanic bug.

Source discrepancy noticed while authoring: Meteor Shower currently appears to grant only
special defense and includes Magic users. The new test deliberately expects both defenses
and Cosmic-only benefits per the design. Do not change the expectation to match that code.
No tests have been compiled or executed as part of adding this suite.

## Additional edge-case tests (not yet executed)
- Weather: exact Acid Rain chip, passive protection, weather suppression, replacement by Meteor Shower, no accumulating stages, Crystal sandstorm immunity.
- Terrain: exact Corrosive healing, grounded Rest restrictions, Spooky Ghost/Normal targeting.
- Status: Poison/dual-type and Clear Body Corroded immunity, Synchronize reflection, Magic Will-O-Wisp fallback, Ice Beam icy-status immunity.
- Forms: normal/regional Beedrill and Familieon battle-end reversion, regional/custom faint-and-revive reversion.
These extend rather than close the remaining coverage list above. A compiled passing run is required before declaring any mechanic verified.
