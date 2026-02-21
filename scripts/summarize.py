
import sys, xml.etree.ElementTree as ET, csv
from datetime import datetime

def parse_output(path):
    tree=ET.parse(path)
    root=tree.getroot()
    stats=[]
    for suite in root.iter('suite'):
        sname=suite.get('name')
        for tc in suite.iter('test'):
            name=tc.get('name')
            status=tc.find('status')
            stats.append({
                'suite': sname,
                'test': name,
                'status': status.get('status'),
                'elapsed': status.get('elapsedtime'),
                'start': status.get('starttime'),
                'end': status.get('endtime'),
            })
    return stats

def write_csv(rows, path):
    with open(path,'w',newline='') as f:
        w=csv.DictWriter(f, fieldnames=['suite','test','status','elapsed','start','end'])
        w.writeheader(); w.writerows(rows)

def write_html(rows, path):
    passed=sum(1 for r in rows if r['status']=='PASS')
    failed=sum(1 for r in rows if r['status']=='FAIL')
    with open(path,'w') as f:
        f.write('<html><head><meta charset="utf-8"><title>Robot Summary</title></head><body>')
        f.write(f'<h1>Robot Summary ({datetime.utcnow().isoformat()}Z)</h1>')
        f.write(f'<p>Passed: {passed} &nbsp; Failed: {failed}</p>')
        f.write('<table border="1" cellspacing="0" cellpadding="4">')
        f.write('<tr><th>Suite</th><th>Test</th><th>Status</th><th>Elapsed(ms)</th><th>Start</th><th>End</th></tr>')
        for r in rows:
            f.write('<tr>' + ''.join(f'<td>{r[k]}</td>' for k in ['suite','test','status','elapsed','start','end']) + '</tr>')
        f.write('</table></body></html>')

if __name__=='__main__':
    if len(sys.argv)<4:
        print('usage: summarize.py output.xml out.csv out.html')
        sys.exit(1)
    rows=parse_output(sys.argv[1])
    write_csv(rows, sys.argv[2])
    write_html(rows, sys.argv[3])
    print(f'wrote {sys.argv[2]} and {sys.argv[3]}')
