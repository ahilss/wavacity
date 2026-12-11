# Audacity 4 toolbar glyphs

Copyright © MuseScore/Audacity and others. Distributed under GPL-3.0-only.
The repository’s LICENSE.txt includes GPLv3.

ToolbarGlyphs.ttf contains glyphs selected from MusescoreIcon.ttf at
Muse Framework commit dc29e8c4dde7bb7de379f74f19a71034e889099f.
Audacity 4.0.2 pins that framework version. The generator lists the
codepoints and fits each glyph inside the original toolbar image’s 2×
bounds. The Envelope, Draw, and Multi-Tool outlines follow the original
Audacity 3 toolbar art. The Envelope outline keeps the solid control points
from that art.

- [Audacity 4.0.2 source](https://github.com/audacity/audacity/tree/7472497768314bcd4c641ef6dc91e366d92b2fcc)
- [Muse Framework font source](https://github.com/musescore/muse_framework/blob/dc29e8c4dde7bb7de379f74f19a71034e889099f/framework/ui/data/MusescoreIcon.ttf)
- [Muse Framework license](https://github.com/musescore/muse_framework/blob/dc29e8c4dde7bb7de379f74f19a71034e889099f/LICENSE.txt)

Run `python3 generate-toolbar-glyphs.py` with Pillow 9.1 or later to
regenerate the embedded 2× atlas.
