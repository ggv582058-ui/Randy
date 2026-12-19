from pathlib import Path
home=Path("RoyalCrystal/RSRoyalHome.inc").read_text()
catalog=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
screens=Path("RoyalCrystal/RSRoyalScreens.h").read_text()
assert home.index('[items addObject:announcement]') < home.index('[items addObject:hero]')
assert 'Sin anuncio publicado' in home and '/v1/royal-announcement' in home
assert 'button.enabled=NO;' in catalog and 'online.enabled=NO;' in catalog
assert 'action.enabled=NO;' in screens and 'organizer.enabled=NO;' in screens
assert 'CRYSTAL SYSTEM' in screens and 'rs_login_glass(rows)' in screens
assert 'rs_owner_badge' in screens
print("PASS: R16 announcement position, disabled catalog entries and iOS crystal panels")
