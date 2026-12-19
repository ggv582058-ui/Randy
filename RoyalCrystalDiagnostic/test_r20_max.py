from pathlib import Path
screen=Path("RoyalCrystal/RSRoyalScreens.h").read_text()
catalog=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
assert 'action.enabled=YES;' in screen and 'Abrir Free Fire MAX' in screen
assert 'action.enabled=NO;' not in screen[screen.index('static UIView *rs_edition_card('):screen.index('static RSRoyalScreen *rs_editions_screen')]
assert '_rsCloudByID' in catalog
assert 'published=_rsCloudByID[remoteID];' in catalog
assert 'visibleName=publishedName.length?publishedName:item.name' in catalog
assert 'Protegidos o no disponibles' not in catalog
assert 'Metadatos protegidos o no disponibles' in catalog
print('PASS: MAX can open, imported UUID patch uses server metadata')
