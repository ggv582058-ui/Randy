#!/usr/bin/env python3
"""Create complete, offline RS catalogs. Only public generic UI copy leaves CI.
No usernames, keys, identifiers, server responses or other user data are inputs.
Translations are machine generated and must still receive linguistic review.
"""
from pathlib import Path
import concurrent.futures, hashlib, json, plistlib, re, time, urllib.parse, urllib.request
ROOT=Path(__file__).resolve().parent
CODES='ar bg bn ca cs da de el en es et fa fi fil fr he hi hr hu id is it ja ko lt lv ms nb nl pl pt-BR ro ru sk sl sr sv ta th tr uk ur vi zh-Hans'.split()
FORMAT=re.compile(r'%(?:\d+\$)?[-+0 #]*(?:\d+|\*)?(?:\.\d+)?(?:ll|l|z)?[@diufegs%]')
def decode(s):return json.loads('"'+s+'"')
def source_pairs():
    pairs=[]
    for p in sorted(ROOT.iterdir()):
        if p.suffix not in ('.h','.inc','.py') or p.name=='localize40.py':continue
        text=p.read_text()
        for es,en in re.findall(r'(?:rs_tr|rs40_translate)\(@"((?:[^"\\]|\\.)*)",\s*@"((?:[^"\\]|\\.)*)"\)',text):
            pairs.append((decode(es),decode(en)))
    pairs.extend({'Azul eléctrico':'Electric blue','Violeta':'Violet','Rosa':'Pink','Dorado':'Gold','Esmeralda':'Emerald','Azul hielo':'Ice blue','Rubí':'Ruby','Grafito':'Graphite','Ámbar solar':'Solar amber','Violeta hielo':'Ice violet','Coral':'Coral','Menta polar':'Polar mint','SISTEMA DETECTADO':'SYSTEM DETECTED','Dispositivo actual':'Current device','DATOS DEL DISPOSITIVO':'DEVICE DETAILS','Modelo':'Model','Sistema':'System','ID privado':'Private ID','TIEMPO DISPONIBLE':'TIME AVAILABLE','FECHAS DE TU LICENCIA':'YOUR LICENSE DATES','Estándar':'Standard','RS MOD ACTIVADO':'RS MOD ACTIVATED','RS MOD DESACTIVADO':'RS MOD DEACTIVATED'}.items())
    return sorted(set(pairs))

def catalog():return dict(source_pairs())

def protect(text):
    tokens=[]
    def token(m):
        marker=f'ZXQ{len(tokens)}QXZ';tokens.append((marker,m.group()));return marker
    return FORMAT.sub(token,text),tokens

def fetch_batch(texts,code,raw_formats=False):
    protected=[];tokens=[]
    for t in texts:
        p,tok=(t,[]) if raw_formats else protect(t);protected.append(p.replace('\n',' '));tokens.append(tok)
    # Numbered separators make missing/merged lines a hard failure, never a
    # silent English fallback. Split individual phrases if batching is altered.
    source=protected[0] if len(texts)==1 else '\n'.join(f'[{i:03d}] {t}' for i,t in enumerate(protected))
    query=urllib.parse.urlencode({'client':'gtx','sl':'en','tl':{'fil':'tl','nb':'no','pt-BR':'pt','zh-Hans':'zh-CN'}.get(code,code),'dt':'t','q':source})
    request=urllib.request.Request('https://translate.googleapis.com/translate_a/single?'+query,headers={'User-Agent':'Mozilla/5.0'})
    error=None
    for attempt in range(3):
        try:
            with urllib.request.urlopen(request,timeout=20) as response:raw=json.load(response)
            translated=''.join(part[0] for part in raw[0] if part and part[0])
            matches=list(re.finditer(r'\[\s*(\d{1,3})\s*\]',translated));values=[]
            if len(texts)==1:chunks=[translated.strip()]
            else:
                if len(matches)!=len(texts) or [int(m[1]) for m in matches]!=list(range(len(texts))):raise ValueError('Translator changed numbered separators')
                chunks=[translated[m.end():matches[i+1].start() if i+1<len(matches) else len(translated)].strip() for i,m in enumerate(matches)]
            for i,value in enumerate(chunks):
                for marker,original in tokens[i]:
                    if value.count(marker)!=1:raise ValueError('Translator altered a format placeholder')
                    value=value.replace(marker,original)
                if not value or sorted(FORMAT.findall(value))!=sorted(FORMAT.findall(texts[i])):raise ValueError('Invalid translated format')
                leading=re.match(r'^\s*',texts[i]).group();trailing=re.search(r'\s*$',texts[i]).group()
                values.append(leading+value+trailing)
            return values
        except ValueError as exc:
            error=exc;break
        except Exception as exc:
            error=exc;time.sleep(min(3*(attempt+1),12))
    if isinstance(error,ValueError) and len(texts)==1 and not raw_formats and 'format' in str(error):return fetch_batch(texts,code,True)
    if isinstance(error,ValueError) and len(texts)>1:
        middle=len(texts)//2;return fetch_batch(texts[:middle],code)+fetch_batch(texts[middle:],code)
    raise RuntimeError(f'{code}: could not translate one UI phrase: {error}')

def main():
    pairs=catalog();(ROOT/'RSRoyalSource.json').write_text(json.dumps(pairs,ensure_ascii=False,sort_keys=True))
    all_pairs=source_pairs();english=sorted({en for es,en in all_pairs});spanish={en:es for es,en in all_pairs}
    digest=hashlib.sha256(json.dumps(all_pairs,sort_keys=True).encode()).hexdigest()
    cache=ROOT/'locales40';cache.mkdir(exist_ok=True)
    seed=ROOT/'RSRoyalLanguages40.zip'
    if seed.exists():
        import zipfile
        with zipfile.ZipFile(seed) as archive:
            for entry in archive.infolist():
                parts=Path(entry.filename).parts
                if len(parts)==2 and parts[0].endswith('.lproj') and parts[1] in ('RSRoyal.strings','source.sha256'):
                    archive.extract(entry,cache)
    def language(code):
        folder=cache/(code+'.lproj');folder.mkdir(exist_ok=True);target=folder/'RSRoyal.strings';stamp=folder/'source.sha256'
        values=plistlib.loads(target.read_bytes()) if target.exists() else {}
        values={key:value for key,value in values.items() if key in english and sorted(FORMAT.findall(key))==sorted(FORMAT.findall(value))}
        formats=json.loads((ROOT/'RSRoyalFormats40.json').read_text()).get(code,{})
        values.update({key:value for key,value in formats.items() if key in english})
        missing=[key for key in english if key not in values]
        if code=='en':values={key:key for key in english}
        elif code=='es':values={key:spanish[key] for key in english}
        else:
            batches=[];batch=[];length=0
            for key in missing:
                if length+len(key)>2200 and batch:batches.append(batch);batch=[];length=0
                batch.append(key);length+=len(key)+7
            if batch:batches.append(batch)
            for batch in batches:
                values.update(zip(batch,fetch_batch(batch,code)));target.write_bytes(plistlib.dumps(values,sort_keys=True));stamp.write_text(digest)
        assert set(values)==set(english),(code,'incomplete key coverage')
        for key,value in values.items():assert sorted(FORMAT.findall(key))==sorted(FORMAT.findall(value)),(code,'format mismatch')
        target.write_bytes(plistlib.dumps(values,sort_keys=True));stamp.write_text(digest)
        print(f'PASS {code}: {len(values)} offline UI phrases',flush=True)
        return code
    pool=concurrent.futures.ThreadPoolExecutor(max_workers=4)
    futures=[pool.submit(language,code) for code in CODES]
    try:
        for future in concurrent.futures.as_completed(futures):future.result()
    except Exception:
        for future in futures:future.cancel()
        pool.shutdown(wait=False,cancel_futures=True)
        raise
    else:pool.shutdown()
    report={'languages':CODES,'phrases':len(english),'catalogHash':digest,'coverage':'complete','translation':'machine; linguistic review pending'}
    (cache/'coverage.json').write_text(json.dumps(report,indent=2));print(json.dumps(report),flush=True)
if __name__=='__main__':main()
