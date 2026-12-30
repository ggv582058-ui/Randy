from pathlib import Path
import hashlib, json, plistlib, struct, sys, zipfile

ROOT = Path(__file__).resolve().parents[1]
PREFIX = 'Payload/WQFiles.app/'
BASE = ROOT/'base-title/RANDY_MOD_RS_RoyalCrystal_R44_SAUL.ipa'
EXPECTED_SHA = '8c292d56a624674b8dd8dcf7713d08af8c90ef897f7fb3abe663193530075741'

def payload(path):
    with zipfile.ZipFile(path) as z:
        assert z.testzip() is None
        return {n: z.read(n) for n in z.namelist() if not n.endswith('/')}

def sha(data): return hashlib.sha256(data).hexdigest()

def sections(data):
    assert struct.unpack_from('<I', data)[0] == 0xfeedfacf
    cursor = 32
    out = {}
    for _ in range(struct.unpack_from('<I', data, 16)[0]):
        cmd, size = struct.unpack_from('<II', data, cursor)
        if cmd == 0x19:
            for i in range(struct.unpack_from('<I', data, cursor+64)[0]):
                p = cursor+72+i*80
                name = data[p:p+16].rstrip(b'\0').decode()
                seg = data[p+16:p+32].rstrip(b'\0').decode()
                length = struct.unpack_from('<Q', data, p+40)[0]
                start = struct.unpack_from('<I', data, p+48)[0]
                flags = struct.unpack_from('<I', data, p+64)[0]
                if start and length and flags & 0xff not in (1, 0x12):
                    out[seg+'/'+name] = sha(data[start:start+length])
        cursor += size
    assert '__TEXT/__text' in out
    return out

assert sha(BASE.read_bytes()) == EXPECTED_SHA
old = payload(BASE)
assert 'SAÚL MOD RS'.encode('utf-16-le') in old[PREFIX+'WQFiles']
ui = (ROOT/'RoyalCrystal/RSRoyalUI.h').read_text()
assert ui.count('UIView *banner=rs37_banner(@"SAÚL MOD RS",') == 1

if sys.argv[1] == 'source':
    print('PASS exact corrected personal Saul source IPA and home title')
elif sys.argv[1] == 'final':
    out = ROOT/'saul163-output/SAUL_MOD_RS_R44_163.ipa'
    new = payload(out)
    assert old.keys() == new.keys()
    changes = [n for n in old if old[n] != new[n]]
    assert set(changes) <= {PREFIX+'Info.plist', PREFIX+'WQFiles', PREFIX+'_CodeSignature/CodeResources'}
    assert sections(old[PREFIX+'WQFiles']) == sections(new[PREFIX+'WQFiles'])
    info = plistlib.loads(new[PREFIX+'Info.plist'])
    expected = plistlib.loads(old[PREFIX+'Info.plist'])
    expected.update(CFBundleVersion='163', CFBundleDisplayName='SAÚL MOD RS')
    assert info == expected
    work = ROOT/'saul163-work'
    assert plistlib.loads((work/'before.plist').read_bytes()) == plistlib.loads((work/'after.plist').read_bytes())
    report = {'build': 163, 'display_name': info['CFBundleDisplayName'], 'home_title': 'SAÚL MOD RS', 'source_sha256': EXPECTED_SHA, 'sha256': sha(out.read_bytes()), 'bytes': out.stat().st_size, 'changed_files': changes, 'all_executable_sections_unchanged': True, 'all_images_unchanged': True, 'entitlements_unchanged': True}
    (out.parent/'verification.json').write_text(json.dumps(report, ensure_ascii=False, indent=2))
    print(json.dumps(report, ensure_ascii=False))
