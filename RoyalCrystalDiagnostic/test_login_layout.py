#!/usr/bin/env python3
"""Protect the login against activating cross-view constraints without ancestors."""
from pathlib import Path
s=Path("RoyalCrystal/RSRoyalScreens.h").read_text()
begin=s.index("static UIView *rs_imperial_divider(void){")
end=s.index("static UILabel *rs_imperial_expiry_label",begin)
div=s[begin:end]
assert div.index("UIStackView *row=rs_stack(@[left,diamond,right]") < div.index("[left.widthAnchor constraintEqualToAnchor:right.widthAnchor].active=YES;")
print("PASS: imperial divider attaches views before the equal-width constraint")
