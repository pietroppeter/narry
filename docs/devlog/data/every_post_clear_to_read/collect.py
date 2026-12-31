# Collects what the agents reported and the results of the evaluation into posts.json and results.json. It ran once, on 31 December 2026, where the reports were. Python because the reports were read with it anyway.
import json,glob,collections,re
D='/home/user/nimarray/docs/devlog/data/every_post_clear_to_read/'
R={f.split('/')[-1][:-5]:json.load(open(f)) for f in sorted(glob.glob('/home/user/posts-work/reports/*.json'))}
n=lambda v:v if isinstance(v,int) else len(v or [])
rows=[]
kinds=collections.Counter();why=collections.Counter()
for p,r in R.items():
    if r.get('words_before') is None: print('partial',p,n(r.get('whole_missing')));continue
    for x in r['corrected'] or []: k=x.get('kind'); kinds[k if k in('too general','number','cause','name or place') else 'other']+=1
    for x in r['unclear'] or []: why[x['why']]+=1
    rows.append({'post':p,'before':r['words_before'],'after':r['words_after']+n(r.get('whole_words_added')),'corrected':n(r['corrected']),'check':n(r['check_findings']),'put_back':n(r['changed_for_nothing']),'sentences':n(r['reader_findings']),'sentences_repaired':n(r['reader_repaired']),'questions':n(r.get('whole_missing')),'questions_answered':n(r.get('whole_repaired'))})
json.dump({'about':'What the agents who rewrote, checked and read each post reported: words of the page before and after, and how many statements or sentences. Collected on 31 December 2026.','kinds of correction':kinds,'why unclear':why,'posts':rows},open(D+'posts.json','w'),indent=0)
key=json.load(open('/home/user/eval-key.json')); rk=json.load(open('/home/user/eval-read-key.json'))
V=collections.defaultdict(list)
for f in sorted(glob.glob('/home/user/eval-out/judge*.json')):
    for x in json.load(open(f)):
        k=key[str(x['pair'])]; V[x['pair']].append([k[x[q]] if x[q] in 'AB' else 'equal' for q in('clearer','rather')])
pairs=[{'post':key[str(p)]['post'],'section':key[str(p)]['heading'],'clearer':[v[0] for v in V[p]],'rather':[v[1] for v in V[p]]} for p in sorted(V)]
inv={(p,w):t for t,(p,w,_) in rk.items()}
G=[('t2144','t4943','t2186','t6305','t1950'),('t2408','t1614','t6991','t1791','t1968'),('t4517','t8104','t7851','t2486','t9779'),('t7468','t9313','t7955','t2542','t3471')]
M=[[inv[(rk[t][0],'new' if rk[t][1]=='old' else 'old')] for t in g] for g in G]
read=[]
for r,g in enumerate(G+[tuple(m) for m in M]):
    d='' if r<4 else 'round2/'
    for t in g: read.append({'reader':r,'post':rk[t][0],'text':rk[t][1],'words':rk[t][2],'sentences':len(json.load(open(f'/home/user/eval-out/{d}{t}.json')))})
nz=lambda s:re.sub(r'\W+',' ',s).strip().lower()
B=json.load(open('/home/user/eval-out/both-new.json')); tenth=[0]*10; miss=0
for p,l in B.items():
    T=nz(open(f"/home/user/eval-read/{inv[(p,'new')]}.txt").read())
    for x in l:
        i=T.find(nz(x['quote']))
        if i<0: miss+=1
        else: tenth[min(9,10*i//len(T))]+=1
print(tenth,miss)
facts=[]
for f in sorted(glob.glob('/home/user/eval-facts/*.json')):
    d=json.load(open(f)); facts.append({'post':f.split('/')[-1][:-5],'section':d['section'],'statements':d['statements'],'wrong_before_too':sum(x['in_old'] for x in d['wrong']),'wrong_from_the_rewrite':sum(not x['in_old'] for x in d['wrong']),'no_source':len(d['no_source']),'put_right':len(d['old_wrong_now_right'])})
json.dump({'about':'The evaluation of 31 December 2026: the votes of three judges on 30 pairs, the sentences eight readers could not follow in ten posts, old and new, and the statements checked in 20 sections.','pairs':pairs,'readings':read,'flagged by both readers, by tenth of the page':tenth,'facts':facts},open(D+'results.json','w'),indent=0)
b=sum(r['before'] for r in rows);a=sum(r['after'] for r in rows);import statistics as s
q=[r['after']/r['before'] for r in rows];print(len(rows),b,a,a/b,s.median(q),min(q),max(q),kinds,why)
