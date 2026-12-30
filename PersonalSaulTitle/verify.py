from pathlib import Path
import hashlib, json, plistlib, struct, sys, zipfile

PREFIX = 'Payload/WQFiles.app/'
SOURCE_SHA = 'c128e110aba1a047c65506b9e302fb6370c1188b920db739fb3c4d74d3bf6836'
SOURCE_NAME = 'RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa'
TITLE = 'SAÚL MOD RS'
ROOT = Path(__file__).resolve().parents[1]

def sha(data):
    return hashlib.sha256(data).hexdigest()

def payload(path):
    with zipfile.ZipFile(path) as z:
        assert z.testzip() is None
        return {n: z.read(n) for n in z.namelist() if not n.endswith('/')}

def source_checks():
    manifest = json.loads((ROOT/'PersonalSaulTitle/source-manifest.json').read_text())
    for name, expected in manifest.items():
        data = (ROOT/name).read_bytes()
        if name == 'RoyalCrystal/RSRoyalUI.h':
            new = 'UIView *banner=rs37_banner(@"SAÚL MOD RS",'.encode()
            old = b'UIView *banner=rs37_banner(@"RANDY MOD RS",'
            assert data.count(new) == 1 and old not in data
            data = data.replace(new, old, 1)
        blob = hashlib.sha1(b'blob '+str(len(data)).encode()+b'\0'+data).hexdigest()
        assert blob == expected, 'Unexpected source change: '+name
    print('PASS exactly one home-title literal differs from the original R44 source')

def check_compiled_title(data):
    assert struct.unpack_from('<I', data)[0] == 0xfeedfacf
    cursor = 32
    utf16 = None
    cfstrings = None
    image_base = None
    for _ in range(struct.unpack_from('<I', data, 16)[0]):
        command, size = struct.unpack_from('<II', data, cursor)
        if command == 0x19:
            if data[cursor+8:cursor+24].rstrip(b'\0') == b'__TEXT':
                image_base = struct.unpack_from('<Q', data, cursor+24)[0]
            for i in range(struct.unpack_from('<I', data, cursor+64)[0]):
                p = cursor+72+i*80
                name = data[p:p+16].rstrip(b'\0')
                address, length, start = struct.unpack_from('<QQI', data, p+32)
                if name == b'__ustring': utf16 = (address, data[start:start+length])
                if name == b'__cfstring': cfstrings = data[start:start+length]
        cursor += size
    assert utf16 and cfstrings, 'Missing Unicode constant strings'
    address, strings = utf16
    encoded = TITLE.encode('utf-16-le')
    offset = strings.find(encoded+b'\0\0')
    assert offset >= 0, 'Accented Saul title missing from compiled Unicode strings'
    # Chained fixups encode the pointer target in its low 36 bits on arm64.
    target = address+offset
    found = False
    for p in range(0, len(cfstrings), 32):
        _, flags, pointer, length = struct.unpack_from('<QQQQ', cfstrings, p)
        raw_target = pointer & ((1 << 36)-1)
        if pointer == target or raw_target == target or raw_target+image_base == target:
            assert length == len(TITLE), 'Incorrect NSString length'
            found = True
    assert found, 'Unicode title not referenced by a compiled NSString'
    print('PASS compiled NSString reads SAÚL MOD RS, including the accented Ú')

mode = sys.argv[1]
base = ROOT/'base-ipa'/SOURCE_NAME
assert sha(base.read_bytes()) == SOURCE_SHA, 'Wrong delivered Saul baseline'
old = payload(base)

if mode == 'prepare':
    source_checks()
    count = 0
    for name, data in old.items():
        if name.endswith('/RSRoyal.strings'):
            relative = name.removeprefix(PREFIX)
            dest = ROOT/'RoyalCrystal/locales40'/relative
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(data)
            count += 1
    assert count == 44
    print('PASS 44 unchanged offline catalogs recovered from delivered Saul IPA')
elif mode == 'compiled':
    compiled = payload(ROOT/'upstream/SAUL-title-compiled.ipa')
    check_compiled_title(compiled[PREFIX+'WQFiles'])
    assert plistlib.loads(compiled[PREFIX+'Info.plist']) == plistlib.loads(old[PREFIX+'Info.plist']), 'Unexpected build metadata change'
    print('PASS rebuilt metadata matches delivered Saul copy')
elif mode == 'final':
    out = ROOT/'saul-title-output'/SOURCE_NAME
    new = payload(out)
    assert new.keys() == old.keys(), 'Files added or removed'
    changed = [name for name in old if old[name] != new[name]]
    assert PREFIX+'WQFiles' in changed
    assert set(changed) <= {PREFIX+'WQFiles', PREFIX+'_CodeSignature/CodeResources'}, changed
    # Signature renewal may leave CodeResources identical when only the main executable changes.
    check_compiled_title(new[PREFIX+'WQFiles'])
    work = ROOT/'saul-title-work'
    assert plistlib.loads((work/'before-entitlements.plist').read_bytes()) == plistlib.loads((work/'after-entitlements.plist').read_bytes())
    report = {'source_sha256': SOURCE_SHA, 'sha256': sha(out.read_bytes()), 'bytes': out.stat().st_size, 'title': TITLE, 'changed_files': changed, 'all_images_and_resources_unchanged': True, 'entitlements_unchanged': True, 'source_change': 'one home-title literal'}
    (out.parent/'verification.json').write_text(json.dumps(report, ensure_ascii=False, indent=2))
    print(json.dumps(report, ensure_ascii=False))
