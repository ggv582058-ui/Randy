from pathlib import Path
catalog=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
assert 'importPatchFromURL:saved password:nil error:&importError' in catalog
assert 'rs_collection_set(imported,' in catalog
assert 'UIActivityViewController *share' not in catalog[catalog.index('- (void)rs_downloadServerPatch:'):catalog.index('- (void)viewDidAppear:',catalog.index('- (void)rs_downloadServerPatch:'))]
assert 'applyToggle:(BOOL)active patch:(WQPatchItem *)patch password:(NSString *)pwd sender:(UISwitch *)sender' in catalog
assert 'setPatchActive:active packageID:patch.packageID password:pwd error:&error' in catalog
assert 'RS MOD ACTIVADO' in catalog and 'RS MOD DESACTIVADO' in catalog
print("PASS: R18 verified download imports .3105 natively; successful toggles show confirmation")
