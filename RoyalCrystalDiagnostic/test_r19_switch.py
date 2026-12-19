from pathlib import Path
s=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
assert 'RSRemotePatchMapV1' in s
assert 'switchRow=rs_stack(@[switchTitle,toggle]' in s
assert 'toggle.enabled=installed!=nil;' in s
assert 'toggle.enabled=YES;' in s
assert 'mapping[identifier]=imported.packageID;' in s
assert '[me applyToggle:switchView.isOn patch:patch password:nil sender:switchView]' in s
assert 'status.text=imported.isApplied?' in s
print("PASS R19: inline server switch, imported package mapping, activation route")
