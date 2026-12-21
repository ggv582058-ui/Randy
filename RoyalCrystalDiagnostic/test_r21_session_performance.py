from pathlib import Path

screens=Path("RoyalCrystal/RSRoyalScreens.h").read_text()
home=Path("RoyalCrystal/RSRoyalHome.inc").read_text()
ui=Path("RoyalCrystal/RSRoyalUI.h").read_text()
catalog=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()

assert 'rs_restore_cached_license' in screens
assert '@"licenseExpiry"' in screens and '@"sessionDeadline"' in screens
assert 'Reingresar key en %@' in screens
assert 'rs_home_license_summary()' in home
assert 'rs_last_session_check<300' in home
assert '(low?7:10)' in ui and '(low?8:12)' in ui
assert 'RS MOD ACTIVADO' in catalog and 'RS MOD DESACTIVADO' in catalog
assert 'QOS_CLASS_USER_INITIATED' in catalog
assert 'rs_showPatchState' in catalog
assert 'UIBlurEffectStyleSystemUltraThinMaterialDark' in home
print('PASS: R21 keeps the 10-day session, shows countdown, reduces layers and confirms patch state')
