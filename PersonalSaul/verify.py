from pathlib import Path
import hashlib, json, os, plistlib, struct, sys, zipfile

BASE_SHA = '7d68732c7328779305247de5a636d64d01d595e345980c2195055e1a8fd29b1d'
PHOTO_SHA = '2e00c92b0c6936c4d93970d4ae06feff119de1c58ea5ca19126fbc8ecc973ace'
PREFIX = 'Payload/WQFiles.app/'
ART = {'RSRoyalHero.jpg', 'RSRoyalIconSource.jpg', 'RSImperialWallpaper.jpg', 'RSRoyalWallpaper.jpg', 'RSRoyalSubBG.jpg'}

def digest(data):
    return hashlib.sha256(data).hexdigest()

def sections(data):
    assert struct.unpack_from('<I', data)[0] == 0xfeedfacf
    count = struct.unpack_from('<I', data, 16)[0]
    cursor = 32
    out = {}
    for _ in range(count):
        command, size = struct.unpack_from('<II', data, cursor)
        if command == 0x19:
            nsections = struct.unpack_from('<I', data, cursor + 64)[0]
            for i in range(nsections):
                offset = cursor + 72 + i * 80
                name = data[offset:offset + 16].rstrip(b'\0').decode()
                segment = data[offset + 16:offset + 32].rstrip(b'\0').decode()
                length = struct.unpack_from('<Q', data, offset + 40)[0]
                start = struct.unpack_from('<I', data, offset + 48)[0]
                flags = struct.unpack_from('<I', data, offset + 64)[0]
                if start and length and flags & 0xff not in (1, 0x12):
                    assert start + length <= len(data)
                    out[segment + '/' + name] = digest(data[start:start + length])
        cursor += size
    assert '__TEXT/__text' in out
    return out

def compare_payload(old, new):
    assert old.keys() == new.keys(), 'Unexpected files added or removed'
    changed = []
    for name, before in old.items():
        if before == new[name]:
            continue
        changed.append(name)
        relative = name.removeprefix(PREFIX)
        allowed = relative in ART | {'Assets.car', 'WQFiles', '_CodeSignature/CodeResources'} or (relative.startswith('AppIcon') and relative.endswith('.png'))
        assert allowed, 'Unexpected change: ' + name
    assert sections(old[PREFIX + 'WQFiles']) == sections(new[PREFIX + 'WQFiles']), 'Executable sections changed'
    assert old[PREFIX + 'Info.plist'] == new[PREFIX + 'Info.plist'], 'Application metadata changed'
    assert new[PREFIX + 'RSRoyalHero.jpg'] == Path('PersonalSaul/Saul.jpg').read_bytes(), 'Hero differs from supplied photo'
    for relative in ART:
        assert old[PREFIX + relative] != new[PREFIX + relative], relative
    assert old[PREFIX + 'Assets.car'] != new[PREFIX + 'Assets.car']
    return changed

mode = sys.argv[1]
base = Path(os.environ['BASE_IPA'])
assert digest(base.read_bytes()) == BASE_SHA, 'Wrong R44 source'
assert digest(Path('PersonalSaul/Saul.jpg').read_bytes()) == PHOTO_SHA, 'Photo changed'
with zipfile.ZipFile(base) as archive:
    old = {x.filename: archive.read(x) for x in archive.infolist() if not x.is_dir()}

if mode == 'base':
    info = plistlib.loads(old[PREFIX + 'Info.plist'])
    assert info['CFBundleVersion'] == '162' and info['CFBundleIdentifier'] == 'cz.dmfiles.ios'
    print('PASS exact R44 build 162 and supplied photo')
elif mode == 'catalog':
    catalog = Path(sys.argv[2])
    (catalog / 'Contents.json').write_text(json.dumps({'info': {'author': 'xcode', 'version': 1}}))
    images = [{'filename': 'AppIcon1024.png', 'idiom': 'universal', 'platform': 'ios', 'size': '1024x1024'}]
    for variant in ['dark', 'tinted']:
        images.append({'appearances': [{'appearance': 'luminosity', 'value': variant}], 'filename': 'AppIcon1024-' + variant + '.png', 'idiom': 'universal', 'platform': 'ios', 'size': '1024x1024'})
    (catalog / 'AppIcon.appiconset/Contents.json').write_text(json.dumps({'images': images, 'info': {'author': 'xcode', 'version': 1}}))
elif mode == 'metadata':
    expected = plistlib.loads(old[PREFIX + 'Info.plist'])
    icons = plistlib.loads(Path(sys.argv[2]).read_bytes())
    for key in ['CFBundleIcons', 'CFBundleIcons~ipad']:
        assert icons[key] == expected[key], 'Icon catalog metadata mismatch: ' + key
    print('PASS icon catalog matches existing unchanged app metadata')
elif mode == 'compare':
    app = Path(os.environ['SAUL_APP'])
    new = {PREFIX + str(p.relative_to(app)): p.read_bytes() for p in app.rglob('*') if p.is_file()}
    changed = compare_payload(old, new)
    parent = app.parents[1]
    assert plistlib.loads((parent / 'original-entitlements.plist').read_bytes()) == plistlib.loads((parent / 'final-entitlements.plist').read_bytes()), 'Entitlements changed'
    Path('saul-output/verification.json').write_text(json.dumps({'source_sha256': BASE_SHA, 'photo_sha256': PHOTO_SHA, 'changed_resources': changed, 'executable_sections_unchanged': True, 'app_metadata_unchanged': True, 'entitlements_unchanged': True}, indent=2))
    print('PASS only branding/icon/signature resources changed; all executable sections, metadata and entitlements preserved')
elif mode == 'final':
    final = Path('saul-output/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa')
    with zipfile.ZipFile(final) as archive:
        assert archive.testzip() is None
        new = {x.filename: archive.read(x) for x in archive.infolist() if not x.is_dir()}
    compare_payload(old, new)
    path = Path('saul-output/verification.json')
    report = json.loads(path.read_text())
    report.update(file=final.name, bytes=final.stat().st_size, sha256=digest(final.read_bytes()))
    path.write_text(json.dumps(report, indent=2))
    print('PASS final private Saul copy', report['sha256'])
