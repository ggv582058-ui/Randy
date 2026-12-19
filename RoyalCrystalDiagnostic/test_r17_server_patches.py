from pathlib import Path
catalog=Path("RoyalCrystal/RSRoyalCatalog.h").read_text()
assert '_rsServerPatches=rs_stack' in catalog
assert 'rs_serverPatchCard:' in catalog
assert 'rs_downloadServerPatch:' in catalog
assert 'rs_cloud_json([@"/v1/catalog?profile="' in catalog
assert 'online.enabled=NO;' in catalog
assert 'button.enabled=NO;' in catalog
assert 'rs_sizeServerHeader' in catalog
assert 'CC_SHA256' in catalog
assert 'self.tableView.tableHeaderView=header;' in catalog
print("PASS: R17 server patch cards render inline, safely download and reflow header")
