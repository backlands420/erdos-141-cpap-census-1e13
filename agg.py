import glob,sys
fs=['f11.txt']+sorted(glob.glob(sys.argv[1] if len(sys.argv)>1 else 'c_*.txt'),key=lambda s:int(s.split('_')[-1][:-4]))
W=[0]*12;B=[0]*12;F=[0]*12;cnt=0;prev=None
for f in fs:
  L=open(f).read().split('\n'); h=L[0].split(); lo,hi=int(h[2]) if False else int(h[1]),int(h[3])
  if prev is not None: assert lo==prev,(f,lo,prev)
  prev=hi; cnt+=int(h[5])
  for l in L[1:]:
    t=l.split()
    if len(t)>=8 and t[0]=='k':
      k=int(t[1]);W[k]+=int(t[3]);B[k]+=int(t[5])
      if not F[k] and int(t[7]): F[k]=int(t[7])
print('X',prev,'pi',cnt)
for k in range(3,12): print(k,W[k],B[k],F[k])
