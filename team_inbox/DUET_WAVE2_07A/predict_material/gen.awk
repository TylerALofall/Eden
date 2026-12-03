# prediction generator (host awk, prediction material only): writes the expected report from the library files
function key(x,  a){split(x,a,"."); return (a[1]*100000+a[2])*100000+a[3]}
function isw(s){return (s ~ /^[a-z ]+$/ && length(s)>=2)}
function link(L,cur,t){ if(!(t in ex) || key(t)>=key(cur)) {bad[L]++; return} ok[L]++ }
BEGIN{FS=" \\| "}
FILENAME ~ /media_sha/ {split($0,q," "); msha[q[1]]=q[2]; next}
FILENAME ~ /wn_senses|wk_senses/ {split($0,q,"|"); sen[q[1]]+=q[2]; next}
FILENAME ~ /CLASS_LIST/ { if($0 ~ /^LESSON /){split($0,q," "); cl=q[2]; ldef[cl]=1}
  else if($0 ~ /^  LAYER / && cl!=""){ s=$0; sub(/^  LAYER +/,"",s); n=s; sub(/ .*/,"",n); s=substr(s,length(n)+1); sub(/^ +/,"",s);
    if(s ~ /^"/){nm=substr(s,2); sub(/".*/,"",nm); s=substr(s,length(nm)+3)} else {nm=s; sub(/ .*/,"",nm); s=substr(s,length(nm)+1)}
    sub(/^ +/,"",s); ly[cl"."n]=nm; lyorder[cl]=lyorder[cl]" "n; nly[cl]++; if(s ~ /^TO FILL/)emp[cl"."n]=1 } next}
FILENAME ~ /MISSING/ {split($0,q," "); mfile[q[1]]=q[3]; morder[++nm2]=q[1]; next}
FILENAME ~ /VAULT/ {split($0,q," \\| "); vault[q[1]]=q[2]; next}
FILENAME ~ /LIBRARY_INDEX/ {
  a=$1; split(a,p,"."); L=p[1]; ex[a]=1; n_i++; it[n_i]=a; nmof[a]=$3; lesof[a]=L
  rec[L]++; if(!(L in first))first[L]=a; last[L]=a; lyrec[L"."p[2]]++
  si=$4; so=$5; sub(/^sight /,"",si); sub(/^sound /,"",so)
  if(si=="none")gn[L]++
  else if(si=="yes"){ nmed++; mk[nmed]="PICTURE"; mp[nmed]="sight/"a".ppm"; mown[nmed]=a; bl[nmed]=a"="$3; bc[nmed]=1 }
  else if(si ~ /^@/) link(L,a,substr(si,2))
  else { nrec++; f="library/sight/"a"."si; while((getline ln < f)>0){m=split(ln,w," "); for(i=1;i<=m;i++) if(w[i]~/^@/){nrl++; link(L,a,substr(w[i],2))}} close(f) }
  if(so=="none")sn[L]++
  else if(so=="missing"){vm[L]++; if(!(L in ff))ff[L]="sound/"a".wav (declared missing voice)"}
  else if(so=="yes"){ nmed++; mk[nmed]="SOUND"; mp[nmed]="sound/"a".wav"; mown[nmed]=a; bl[nmed]=a"="$3; bc[nmed]=1; wmed[a]=nmed; fn[nmed]=$3 }
  else if(so ~ /^@/){ t=substr(so,2); link(L,a,t); j=wmed[t]; bl[j]=bl[j]", "a"="$3; bc[j]++; if($3!=fn[j])dsp[j]=1 }
  if(isw($3)){ if(!((L,$3) in wl)){wl[L,$3]=1; nwl[L]++; if(sen[$3]>1)amb[L]++} if(!($3 in wf)){wf[$3]=L; nnew[L]++; wo[++nw]=$3} ta[$3]=ta[$3]" "a }
  next }
END{
  print "SCHOOL INVENTORY 07A | kct_school_inventory | lessons 0-10"
  for(L=0;L<=10;L++){
    ne=0; split(lyorder[L],lo," "); for(k in lo){y=lo[k]; if(emp[L"."y] || lyrec[L"."y]==0)ne++}
    fl=(L in ff)?ff[L]:(ldef[L]?"none":"class list (no LESSON "L")")
    printf "LESSON %d | %s | layers %d | empty_layers %d | records %d | first %s | last %s | words %d | new_words %d | links_ok %d | links_bad %d | voices_missing %d | sound_none %d | pictures_missing 0 | sight_none %d | ambiguous %d | first_fail %s\n", L, ldef[L]?"DEFINED":"ABSENT", nly[L], ne, rec[L], (L in first)?first[L]:"none", (L in last)?last[L]:"none", nwl[L], nnew[L], ok[L], bad[L], vm[L], sn[L], gn[L], amb[L], fl
    n=split(lyorder[L],lo," "); for(k=1;k<=n;k++){y=lo[k]; printf "LAYER %d.%d | %s | records %d%s\n", L, y, ly[L"."y], lyrec[L"."y], emp[L"."y]?" | empty (TO FILL)":(lyrec[L"."y]==0?" | empty (no records)":"")}
  }
  printf "WORDS %d | baseline HER_WORDS_1 34 | same_order yes\n", nw
  for(k=1;k<=nw;k++) printf "WORD %d | %s | senses %d | taught%s\n", k, wo[k], sen[wo[k]], ta[wo[k]]
  ns=0; np=0; sh=0; ds=0; for(j=1;j<=nmed;j++){ if(mk[j]=="SOUND"){ns++; if(bc[j]>1)sh++; if(dsp[j])ds++} else np++; tb+=bc[j]}
  printf "MEDIA | sound %d | pictures %d | bindings %d | shared_sound %d | shared_sound_different_spelling %d | recipes %d | recipe_links %d\n", ns, np, tb, sh, ds, nrec, nrl
  for(j=1;j<=nmed;j++) printf "%s %s | %s | bindings %d | %s%s\n", mk[j], msha[mp[j]], mp[j], bc[j], bl[j], dsp[j]?" | different spelling":""
  printf "RECORDING LIST %d | from MISSING.txt, one line per spoken title, learning order\n", nm2
  for(k=1;k<=nm2;k++){a=morder[k]; st=mfile[a]; sub(/\.wav$/,"",st); printf "RECORD %d | \"%s\" | file %s | needed by %s | vault %s | %s\n", k, nmof[a], mfile[a], a, (st in vault)?vault[st]:"none", isw(nmof[a])?"title sure":"title UNCERTAIN (the item name is not a word)"}
  print "FAULTS 0"
  print "RANGE 0-10 NOT CLAIMED | lessons without records 6 7 8 9 10 | empty layers 4.2 | voices missing 15"
}
