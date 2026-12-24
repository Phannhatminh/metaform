#!/usr/bin/env python3
"""Lập sổ mọi phiên chat còn dấu vết trên máy -> so-phien.csv. Chỉ đọc các kho chat.
Chạy lại được: các cột ghi tay (nhan, da_doc, ly_do) được giữ theo khoá (nguon, phien)."""
import collections, csv, datetime, glob, json, os, sqlite3

H = os.path.expanduser('~')
APP = H + '/Library/Application Support/'
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'so-phien.csv')
COLS = ['nguon', 'phien', 'ngay_dau', 'ngay_cuoi', 'thu_muc', 'tieu_de', 'tin_cua_ban', 'con_gi', 'bi_nen',
        'quan_he', 'nhan', 'da_doc', 'ly_do']
rows = []

def day(t):
    if not t: return ''
    if isinstance(t, str): d = datetime.datetime.fromisoformat(t.replace('Z', '+00:00')).astimezone()
    else: d = datetime.datetime.fromtimestamp(t / 1000)
    return d.strftime('%Y-%m-%d')

def short(p): return (p or '').replace(H, '~')

def add(nguon, phien, days, thu_muc, tieu_de, n, con_gi, quan_he='', bi_nen=''):
    days = sorted(x for x in days if x)
    rows.append(dict(nguon=nguon, phien=phien, ngay_dau=days[0] if days else '', ngay_cuoi=days[-1] if days else '',
                     thu_muc=short(thu_muc), tieu_de=' '.join((tieu_de or '').split())[:80], tin_cua_ban=n,
                     con_gi=con_gi, bi_nen=bi_nen, quan_he=quan_he, nhan='', da_doc=0, ly_do=''))

def text(c):
    return c if isinstance(c, str) else '\n'.join(b.get('text', '') for b in c if b.get('type') == 'text')

def typed(d):
    """Lời người dùng gõ. Trả về None nếu là tin do máy sinh ra."""
    if d.get('isSidechain'): return None
    if d.get('type') == 'attachment':
        a = d['attachment']
        ok = a.get('type') == 'queued_command' and (a.get('origin') or {}).get('kind') == 'human'
        return (a['prompt'] if isinstance(a['prompt'], str) else text(a['prompt'])) if ok else None
    if d.get('type') != 'user' or d.get('isMeta') or d.get('isCompactSummary') or 'toolUseResult' in d: return None
    if (d.get('origin') or {}).get('kind') not in (None, 'human'): return None
    if str(d.get('entrypoint')).startswith('sdk-'): return None      # chạy bằng script, không phải bạn gõ
    c = d['message']['content']
    if not isinstance(c, str) and any(b.get('type') == 'tool_result' for b in c): return None
    t = text(c)
    if t.lstrip().startswith(('<command-', '<local-command-', '[Request interrupted', 'Caveat:', '<bash-')): return None
    return t

# 1. Claude Code và app Claude
app = {}
for f in glob.glob(APP + 'Claude/claude-code-sessions/**/*.json', recursive=True):
    d = json.load(open(f))
    if isinstance(d, dict) and d.get('cliSessionId'): app[d['cliSessionId']] = d
hist = collections.defaultdict(list)
for l in open(H + '/.claude/history.jsonl'):
    d = json.loads(l)
    hist[d.get('sessionId') or 'khong-ma:' + (d.get('project') or '')].append(d)

owner = collections.defaultdict(set); info = {}
for f in glob.glob(H + '/.claude/projects/*/*.jsonl'):
    s = os.path.basename(f)[:-6]; n = 0; ts = []; cwd = title = ''; comp = 0; first = ''; machine = True
    for l in open(f):
        try: d = json.loads(l)
        except ValueError: continue
        if d.get('type') == 'custom-title': title = d['customTitle']
        if d.get('type') == 'ai-title' and not title: title = d['aiTitle']
        if d.get('isCompactSummary'): comp += 1
        cwd = cwd or d.get('cwd') or ''
        if d.get('type') == 'user':
            owner[d['uuid']].add(s)
            machine = machine and str(d.get('entrypoint')).startswith('sdk-')
        t = typed(d)
        if t is not None:
            n += 1; ts.append(day(d.get('timestamp'))); first = first or t
        elif d.get('timestamp') and not ts and d.get('type') == 'user': ts.append(day(d['timestamp']))
    info[s] = [n, ts, cwd, title or first, comp, machine]
shared = collections.Counter(tuple(sorted(v)) for v in owner.values() if len(v) > 1)
rel = collections.defaultdict(list)
for g, k in shared.items():
    for s in g: rel[s].append(f"chung {k} bản ghi với {', '.join(x[:8] for x in g if x != s)}")
for s, (n, ts, cwd, title, comp, machine) in info.items():
    extra = len(hist.get(s, []))
    note = rel[s] + ([f'history.jsonl có {extra} dòng'] if extra > n else []) + (['chạy bằng script'] if machine and ts else [])
    add('app Claude' if s in app else 'Claude Code', s, ts, cwd, (app.get(s) or {}).get('title') or title, n,
        'bản ghi đầy đủ', '; '.join(note), comp or '')
for s, ds in hist.items():
    if s in info: continue
    add('Claude Code', s, [day(d['timestamp']) for d in ds], ds[0].get('project'), ds[0]['display'],
        sum(1 for d in ds if not d['display'].startswith('/')), 'chỉ còn lời bạn gõ',
        'gộp các dòng không có mã phiên' if s.startswith('khong-ma:') else '')

# 2. App Tables / rooms: cùng mã chat ở nhiều thư mục là một phiên
R = H + '/dev/projects/metaform-tables/'
rooms = collections.defaultdict(list)
for base in (R + 'tables-rooms/data/', R + 'demo-data/'):
    for f in glob.glob(base + '**/chat.json', recursive=True):
        key = f[len(base):-len('/chat.json')]
        rooms[key].append(f)
for key, fs in rooms.items():
    m = max((json.load(open(f)) for f in fs), key=len)
    own = [x for x in m if x.get('role') == 'owner']
    same = len({open(f).read() for f in fs}) == 1
    add('app Tables (rooms)', key, [day(x.get('createdAt')) for x in own], os.path.dirname(fs[0]), own[0]['text'] if own else '',
        len(own), 'bản ghi đầy đủ', f'{len(fs)} bản sao, ' + ('giống nhau' if same else 'KHÁC nhau') if len(fs) > 1 else '')

# 3. Codex
for l in open(H + '/.codex/session_index.jsonl'):
    s = json.loads(l)['id']
    ds = [d for d in map(json.loads, open(H + '/.codex/history.jsonl')) if d['session_id'] == s]
    db = sqlite3.connect(f'file:{H}/.codex/state_5.sqlite?mode=ro', uri=True)
    t = db.execute('select title,cwd from threads where id=?', (s,)).fetchone() or ('', '')
    add('Codex', s, [day(d['ts'] * 1000) for d in ds], t[1], t[0], len(ds), 'bản ghi đầy đủ')

# 4. Gemini (Antigravity): tệp .pb không đọc được nội dung
for f in glob.glob(H + '/.gemini/antigravity/conversations/*.pb'):
    s = os.path.basename(f)[:-3]
    more = os.listdir(H + '/.gemini/antigravity/brain/' + s) if os.path.isdir(H + '/.gemini/antigravity/brain/' + s) else []
    add('Gemini', s, [], '', '', '?', 'tệp .pb, chưa giải mã được' + ('; còn kế hoạch và walkthrough' if more else ''), '3 bản sao')

# 5. Cursor
db = sqlite3.connect('file:' + (APP + 'Cursor/User/globalStorage/state.vscdb').replace(' ', '%20') + '?mode=ro', uri=True)
for k, v in db.execute("select key,value from cursorDiskKV where key like 'composerData:%'").fetchall():
    d = json.loads(v) if v else None
    if not d: continue
    n = sum(1 for x in (d.get('fullConversationHeadersOnly') or d.get('conversation') or []) if x.get('type') == 1)
    if n: add('Cursor', d['composerId'], [day(d.get('createdAt'))], '', d.get('name'), n, 'bản ghi trong state.vscdb')

# 6. Phiên cloud của app Claude: trên máy chỉ có mã phiên và thư mục
for f in glob.glob(APP + 'Claude/local-agent-mode-sessions/*/*/remote-session-spaces.json'):
    for x in json.load(open(f))['entries']:
        add('app Claude (cloud)', x['sessionId'], [], '; '.join(short(p) for p in x['folders']), '', '?',
            'chỉ có mã phiên và thư mục', 'tài khoản ' + f.split('/')[-3][:8])

old = {}
if os.path.exists(OUT):
    for r in csv.DictReader(open(OUT)): old[r['nguon'], r['phien']] = r
for r in rows:
    o = old.get((r['nguon'], r['phien']))
    if o: r.update({c: o[c] for c in ('nhan', 'da_doc', 'ly_do')})
rows.sort(key=lambda r: (r['ngay_dau'] or '9999', r['nguon'], r['phien']))
assert len({(r['nguon'], r['phien']) for r in rows}) == len(rows), 'trùng khoá phiên'
with open(OUT, 'w', newline='') as fh:
    w = csv.DictWriter(fh, COLS); w.writeheader(); w.writerows(rows)

tot = collections.defaultdict(lambda: [0, 0])
for r in rows:
    k = (r['nguon'], r['con_gi']); tot[k][0] += 1; tot[k][1] += int(r['tin_cua_ban']) if r['tin_cua_ban'] != '?' else 0
for k, v in sorted(tot.items()): print(*v, *k, sep=' | ')
print('tổng', len(rows), 'phiên,', sum(v[1] for v in tot.values()), 'tin')
