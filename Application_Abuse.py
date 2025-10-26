import sys
import re
from collections import defaultdict

# --- Yardımcı: satırı güvenli biçimde 8 alana tokenize et ---
# "..." ve [ ... ] bloklarını tek token sayar; diğerleri boşlukla ayrılır.
TOKEN_RE = re.compile(r'(".*?"|\[.*?\]|\S+)')

# PDF isteği: "GET /document/<digits>.pdf HTTP/1.1"
PDF_RE = re.compile(r'^GET\s+/document/(\d+)\.pdf\s+HTTP/1\.1$')

# Tarih: [dd/Mmm/YYYY:HH:mm:ss] -> gün anahtarı: dd/Mmm/YYYY
DAY_RE = re.compile(r'\[(\d{2}/[A-Za-z]{3}/\d{4}):')

# Kurallar satırından eşik okumak için
RULE_K = {'agent', 'ip', 'pdf', 'session', 'crawl'}
RULE_RE = re.compile(r'\b(agent|ip|pdf|session|crawl)\s*=\s*(\d+)\b', re.I)

def parse_rules(line):
    rules = {}
    for k, v in RULE_RE.findall(line):
        rules[k.lower()] = int(v)
    return rules

def normalize_header(hline):
    # "Host, Client IP, Id, Date, Request, HTTP Status, User Agent, Session Cookie"
    cols = [c.strip() for c in hline.split(',')]
    # normalize to fixed keys
    norm = []
    for c in cols:
        x = c.lower()
        if x == 'client ip': x = 'client ip'
        elif x == 'http status': x = 'http status'
        elif x == 'user agent': x = 'user agent'
        elif x == 'session cookie': x = 'session cookie'
        elif x == 'host': x = 'host'
        elif x == 'id': x = 'id'
        elif x == 'date': x = 'date'
        elif x == 'request': x = 'request'
        else:
            # beklenmeyen başlık — yine de ekle
            pass
        norm.append(x)
    return norm

def get_day(datestr):
    m = DAY_RE.search(datestr)
    return m.group(1) if m else None

def main():
    lines = [ln.rstrip('\n') for ln in sys.stdin if ln.strip() != '']
    if not lines:
        print("N/A")
        return

    # İlk satır toplam satır sayısı olabilir; sayısal ve içinde '=' yoksa atla
    i = 0
    first = lines[0].strip()
    if first.isdigit() and '=' not in first and ',' not in first:
        i += 1  # satır sayısını kullanmıyoruz

    if i >= len(lines):
        print("N/A")
        return

    # Kural satırı
    rules_line = lines[i].strip()
    rules = parse_rules(rules_line)
    i += 1

    # Başlık satırı
    if i >= len(lines):
        print("N/A")
        return
    header = normalize_header(lines[i])
    i += 1

    # Hangi indeks hangi alan?
    name_to_idx = {name: idx for idx, name in enumerate(header)}
    required = ['host','client ip','id','date','request','http status','user agent','session cookie']
    if any(k not in name_to_idx for k in required):
        # Başlık beklenenden farklıysa yine de devam etmeyi deneyelim;
        # fakat alanlar yoksa anlamlı analiz yapılamaz.
        missing = [k for k in required if k not in name_to_idx]
        if missing:
            print("N/A")
            return

    # İstatistik yapıları (günlük)
    # stats[id][day] = {
    #   'agents': set(), 'ips': set(), 'sessions': set(),
    #   'pdf_count': int, 'crawl_prev': int|None, 'crawl_run': int, 'crawl_max': int
    # }
    stats = defaultdict(lambda: defaultdict(lambda: {
        'agents': set(),
        'ips': set(),
        'sessions': set(),
        'pdf_count': 0,
        'crawl_prev': None,
        'crawl_run': 0,
        'crawl_max': 0,
    }))

    # Logları işle
    for line in lines[i:]:
        toks = TOKEN_RE.findall(line)
        if len(toks) < len(header):
            # Beklenen alan sayısı tutmuyor
            continue

        # İlgili alanları sıradan çek
        def val(key):
            return toks[name_to_idx[key]]

        try:
            http_status = int(val('http status'))
        except:
            continue

        if http_status != 200:
            continue

        _id = val('id')
        if _id == '-' or _id == '' or _id is None:
            # Id yoksa bu kayıt ihlal değerlendirmesine girmez
            continue

        day = get_day(val('date'))
        if not day:
            continue

        ip = val('client ip')
        agent = val('user agent')
        sess = val('session cookie')
        # Çift tırnakları temizle
        if agent.startswith('"') and agent.endswith('"'):
            agent = agent[1:-1]
        if sess.startswith('"') and sess.endswith('"'):
            sess = sess[1:-1]
        req = val('request')
        if req.startswith('"') and req.endswith('"'):
            req = req[1:-1]

        st = stats[_id][day]
        # set'ler
        st['agents'].add(agent)
        st['ips'].add(ip)
        st['sessions'].add(sess)

        # PDF mi?
        m = PDF_RE.match(req)
        if m:
            st['pdf_count'] += 1
            cur_no = int(m.group(1))
            if st['crawl_prev'] is None:
                st['crawl_prev'] = cur_no
                st['crawl_run'] = 1
                st['crawl_max'] = max(st['crawl_max'], st['crawl_run'])
            else:
                if cur_no == st['crawl_prev'] + 1:
                    st['crawl_run'] += 1
                else:
                    st['crawl_run'] = 1
                st['crawl_prev'] = cur_no
                if st['crawl_run'] > st['crawl_max']:
                    st['crawl_max'] = st['crawl_run']

    # İhlalleri topla
    results = {}
    for _id, days in stats.items():
        for day, st in days.items():
            # Sadece tanımlı kuralları kontrol et
            if 'agent' in rules and len(st['agents']) >= rules['agent']:
                results.setdefault((_id, 'agent'), len(st['agents']))
            if 'ip' in rules and len(st['ips']) >= rules['ip']:
                results.setdefault((_id, 'ip'), len(st['ips']))
            if 'pdf' in rules and st['pdf_count'] >= rules['pdf']:
                results.setdefault((_id, 'pdf'), st['pdf_count'])
            if 'session' in rules and len(st['sessions']) >= rules['session']:
                results.setdefault((_id, 'session'), len(st['sessions']))
            if 'crawl' in rules and st['crawl_max'] >= rules['crawl']:
                results.setdefault((_id, 'crawl'), st['crawl_max'])

    if not results:
        print("N/A")
        return

    # Sıralama: id, sonra ihlal tipi (alfabetik)
    out = []
    for (id_, typ) in sorted(results.keys(), key=lambda x: (x[0], x[1])):
        out.append(f"{id_} {typ}={results[(id_, typ)]}")
    print("\n".join(out))

if __name__ == "__main__":
    main()
