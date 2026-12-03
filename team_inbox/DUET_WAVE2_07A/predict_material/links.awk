function key(x,  a){split(x,a,"."); return a[1]*100000000+a[2]*100000+a[3]}
function chk(L,cur,t){ if(!(t in ex)){bad[L]++; miss[L]++; if(!(L in ff))ff[L]=cur" -> @"t; return}
  if(key(t)==key(cur)){bad[L]++; self[L]++; return} if(key(t)>key(cur)){bad[L]++; fwd[L]++; return} ok[L]++ }
FNR==NR{ex[$1]=1; next}
{ split($1,a,"."); L=a[1]; cur=$1; si=$4; so=$5; sub(/^sight /,"",si); sub(/^sound /,"",so);
  if(si ~ /^@/) chk(L,cur,substr(si,2)); if(so ~ /^@/) chk(L,cur,substr(so,2)); idx[L]+=(si~/^@/)+(so~/^@/);
  if(si ~ /^(color|card|word|level|dot|shape)$/){ f="sight/"cur"."si; while((getline ln < f)>0){ n=split(ln,w," "); for(i=1;i<=n;i++) if(w[i]~/^@/){rec[L]++; chk(L,cur,substr(w[i],2))} } close(f) } }
END{for(L=0;L<=5;L++) print L, "ok",ok[L]+0,"bad",bad[L]+0,"fwd",fwd[L]+0,"self",self[L]+0,"miss",miss[L]+0,"idx",idx[L]+0,"rec",rec[L]+0}
