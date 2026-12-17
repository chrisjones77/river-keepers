# River Keepers: ICON game research and design

This is an original graphical treatment-plant game for ELKS, inspired by the
interaction styles described for ICON lessonware. It does not copy historical
art, code, names of characters, or claim a faithful reconstruction.

## Sources and confidence

- York University Computer Museum, CEMCorp ICON catalogue:
  https://museum.eecs.yorku.ca/items/show/350
  Institutional evidence for the machine, graphics environment, and selected
  1987 software including Offshore Fishing and The Bartlett Saga. A catalogue
  confirms a title, not the details of its gameplay.
- Jacob Filipp, Ontario's ICON Computer:
  https://jacobfilipp.com/icon/
  Retrospective article with screenshots and disk inventories, including Robot
  R & D, Offshore Fishing, Mathrace, and Keep It Running. Useful visual and
  collection context; not a contemporary manual.
- Offshore Fishing player recollection:
  https://steamcommunity.com/app/3483740/discussions/0/603040822196314927/
  Describes a map used to select fishing locations, a side-view activity, a
  trackball-controlled net, hazards and selling the catch. This is one player's
  account, not independently verified rules or timings.
- Robot R&D identification and memories:
  https://retrocomputing.stackexchange.com/questions/2415/1980s-pc-educational-game-where-you-build-robots/4950
  https://www.reddit.com/r/gaming/comments/dwvj6p/
  Retrospective descriptions of assembling robots and testing them in physical
  challenges. Exact mechanics remain uncertain.
- Broader retrospective game descriptions:
  https://en.wikipedia.org/wiki/ICON_%28microcomputer%29
  Describes Mathrace as solving problems to move an avatar, and Peggy's Potluck
  as selecting ingredients and getting diners' feedback. These descriptions
  suggest visible progress and character response; they are secondary evidence.

## Applied design

| Inspiration | Original implementation |
| --- | --- |
| Offshore Fishing's map/activity switch | Walk between four plant stations and enter a close-up workbench. |
| Robot R&D's build/test loop | Pump inspection and repair, independent sample comparison, explicit verification. |
| Mathrace's visible achievement | Three session badges, awarded for defensible completed handoffs. |
| Peggy's Potluck's response to choices | Beaver companion and distinct feedback for verified repair, responsible deferral, or incomplete handoff. |
| Low-resolution illustrated environments | Original four-colour river, fish, trees, pump, sample jar, aeration basin and office. |

## Play and boundaries

On the map, use left/right arrows, [ / ], or Tab to choose a station. Enter or
Space visits it. In the station, the same selection keys choose tools; Enter or
Space performs the selected action. Costs and rejection reasons appear before
use. 2 returns to the map. Existing action-letter shortcuts remain available.
M toggles animation. R retries; N changes mission. Badges survive R/N but are
session-only and reset when the program exits. A sound unresolved deferral also
earns a badge; it is shown as unresolved, never as a repaired plant.

Animations are cosmetic; waiting or browsing never spends shift time or alters
simulation/evidence. They do not encode hidden findings: mount condition is
revealed by inspection, and independent readings require a sample. This is a
fictional, deliberately simplified game with no operational plant model.

The update improves exploration, discoverability, feedback and visual life.
It retains the three existing missions and deterministic resource rules.
Trackball controls, an arcade subgame and persistent campaign saves are
not implemented in this revision.

A subsequent sound update adds original speaker cues; these are not taken from historical games.
