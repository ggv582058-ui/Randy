from pathlib import Path
import sys

kit = Path(sys.argv[1])
out = Path(sys.argv[2])
out.mkdir(parents=True, exist_ok=True)
# Compile the shipping UI unchanged; exclude only the file/access engine.
(out / 'RSRoyalUI.h').write_text((kit / 'RSRoyalUI.h').read_text())
screens = (kit / 'RSRoyalScreens.h').read_text()
(out / 'RSRoyalScreens.h').write_text(screens[:screens.index('@interface RSRoyalLicenseController')])
home = (kit / 'RSRoyalHome.inc').read_text()
(out / 'RSRoyalHome.inc').write_text(home[:home.index('// Check the signed session')])
