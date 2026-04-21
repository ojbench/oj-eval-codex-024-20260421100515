#!/usr/bin/env python3
import argparse, os, json, requests
from datetime import datetime

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--token', default=os.environ.get('ACMOJ_TOKEN'))
    ap.add_argument('--problem-id', type=int, required=True)
    ap.add_argument('--language', required=True)
    ap.add_argument('--code-file', required=True)
    args = ap.parse_args()
    if not args.token:
        print('Error: Missing token; pass --token or set ACMOJ_TOKEN')
        raise SystemExit(1)
    with open(args.code_file,'r',encoding='utf-8') as f:
        code = f.read()
    headers={
        'Authorization': f'Bearer {args.token}',
        'Content-Type': 'application/x-www-form-urlencoded',
        'User-Agent': 'ACMOJ-Python-Client/2.2'
    }
    data={'language': args.language, 'code': code}
    r=requests.post(f'https://acm.sjtu.edu.cn/OnlineJudge/api/v1/problem/{args.problem_id}/submit',
                    headers=headers, data=data, timeout=20, proxies={'https': None, 'http': None})
    r.raise_for_status()
    res=r.json()
    print(json.dumps(res))
    if 'id' in res:
        try:
            with open('/workspace/submission_ids.log','a') as lf:
                lf.write(json.dumps({'timestamp': datetime.now().isoformat(sep=' ', timespec='seconds'), 'submission_id': res['id']})+'\n')
        except Exception:
            pass

if __name__=='__main__':
    main()
