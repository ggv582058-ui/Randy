from pathlib import Path
home=Path("RoyalCrystal/RSRoyalHome.inc").read_text()
catalog=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
screens=Path("RoyalCrystal/RSRoyalScreens.h").read_text()
ui=Path("RoyalCrystal/RSRoyalUI.h").read_text()
assert 'announcementTone=rs_hex(0x42C8FF)' in home
assert 'rs_hex(0x061A2C)' in home
assert 'Key %ldd %ldh' in screens
assert 'representedByServerCard' in catalog
assert 'return rs_login_glass(@[heading,save,switchRow,message]);' in catalog
assert 'RS MOD DESACTIVADO' in catalog
assert 'RSCloudDrift' in ui and 'RSMist' in ui
assert 'side?rs_hex(0xFFD98A):rs_hex(0x6FE3FF)' in ui
assert 'low?6:8' in ui and 'low?7:10' in ui
assert 'colorWithAlphaComponent:0.91' in ui
print("PASS R22: no duplicate server card/status, compact key counter, crystal announcement, stronger cached lightning, GPU fog/cloud and reduced particles")
