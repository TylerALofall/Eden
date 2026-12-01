/* Piece A, WO_SCHOOL_COLLECTOR_1. Installed library directories are
 * supplied by the trunk installer. All incoming bytes stay in memory
 * during preflight. Only computed numeric addresses become host paths. */
struct kct_obj {
    char *base;
    long cap;
};
long sys_read(long fd,char *buf,long n);
long sys_write(long fd,char *buf,long n);
long sys_open(char *collect_path,long flags,long mode);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"
#include "kct_zip.c"
#define COLLECT_LIMIT 1048576
#define COLLECT_ROWS 4096
char collect_xml[COLLECT_LIMIT];
char collect_bytes[COLLECT_LIMIT];
char collect_prior[COLLECT_LIMIT];
char collect_catalog[COLLECT_LIMIT];
char collect_pool[COLLECT_LIMIT];
long collect_used;
long collect_rows;
long collect_classes[COLLECT_ROWS];
long collect_names[COLLECT_ROWS];
long collect_addresses[COLLECT_ROWS];
long collect_canonical[COLLECT_ROWS];
long collect_sound_name[COLLECT_ROWS];
long collect_sight_name[COLLECT_ROWS];
long collect_staged[12288];
long collect_pending[12288];
long collect_submitted[COLLECT_ROWS];
long collect_entries;
char collect_package[4096];
char collect_entry[4096];
char collect_path[4096];
char collect_relative[4096];
char collect_class_name[4096];
char collect_label[4096];
char *collect_problem;
char *collect_subject;
char *collect_cursor;
char *collect_tags[6];
char *collect_values[6];
long collect_new_count;
long collect_same_count;
long collect_file_count;
long collect_missing_count;
char collect_index_text[COLLECT_LIMIT];
char collect_missing_text[COLLECT_LIMIT];
char collect_digest[32];
char collect_hex[65];

long collect_length_of(char *s) {
    long i;
    i=0;
    while (s[i]) i++;
    return i;
}

long collect_match(char *a,char *b,long n) {
    long i;
    i=0;
    while (i<n) {
        if (a[i]!=b[i]) return 0;
        i++;
    }
    return 1;
}

long collect_starts(char *s,char *prefix) {
    while (*prefix) {
        if (*s!=*prefix) return 0;
        s++;
        prefix++;
    }
    return 1;
}

long collect_equal(char *a,char *b) {
    return collect_length_of(a)==collect_length_of(b) && collect_starts(a,b);
}

long collect_ends(char *s,char *suffix) {
    long n;
    n=collect_length_of(s)-collect_length_of(suffix);
    return n>=0 && collect_equal(s+n,suffix);
}

long collect_fail(char *msg) {
    if (!collect_problem)collect_problem=msg;
    return 0;
}

long collect_append(char *dst,long cap,char *s) {
    long i;
    i=collect_length_of(dst);
    if (collect_length_of(s)>=cap-i) return collect_fail("capacity");
    while (*s) {
        dst[i]=*s;
        i++;
        s++;
    }
    dst[i]=0;
    return 1;
}

long collect_number(char *dst,long cap,long n) {
    char rev[32];
    long i;
    i=31;
    rev[i]=0;
    while (1) {
        i--;
        rev[i]=48+n%10;
        n=n/10;
        if (!n) break;
    }
    return collect_append(dst,cap,rev+i);
}

long collect_keep(char *s) {
    long at;
    long n;
    at=collect_used;
    n=collect_length_of(s)+1;
    if (n>COLLECT_LIMIT-collect_used) {
        collect_fail("catalog capacity");
        return 0;
    }
    while (n) {
        collect_pool[collect_used]=*s;
        collect_used++;
        s++;
        n--;
    }
    return at;
}
/* Missing (-2) is distinct from all other read failures. */

long collect_read_local(char *p,char *dst,long cap) {
    long fd;
    long total;
    long got;
    char extra[1];
    fd=sys_open(p,0,0);
    if (fd==-2) return -2;
    if (fd<0) return -1;
    total=0;
    while (total<cap) {
        got=sys_read(fd,dst+total,cap-total);
        if (got<0) {
            sys_close(fd);
            return -1;
        }
        if (!got) break;
        total=total+got;
    }
    if (total==cap && sys_read(fd,extra,1)!=0) {
        sys_close(fd);
        return -1;
    }
    if (sys_close(fd)<0) return -1;
    return total;
}

long collect_write_all(long fd,char *s,long n) {
    long k;
    while (n>0) {
        k=sys_write(fd,s,n);
        if (k<=0) return 0;
        s=s+k;
        n=n-k;
    }
    return 1;
}

long collect_save(char *p,char *s,long n,long flags) {
    long fd;
    long ok;
    fd=sys_open(p,flags,420);
    if (fd<0) return 0;
    ok=collect_write_all(fd,s,n);
    if (sys_close(fd)<0) return 0;
    return ok;
}

long collect_white(long c) {
    return c==32 || c==10 || c==13 || c==9;
}

char *collect_skip(char *p) {
    while (collect_white(*p))p++;
    return p;
}

char *collect_token(char *p,char *out) {
    long n;
    long quoted;
    p=collect_skip(p);
    n=0;
    quoted=*p==34;
    if (quoted)p++;
    while (*p) {
        if (quoted && *p==34) break;
        if (!quoted && collect_white(*p)) break;
        if (n>=4094) {
            collect_fail("class token too long");
            break;
        }
        out[n]=*p;
        p++;
        n++;
    }
    if (quoted && *p!=34)collect_fail("unclosed class token");
    else if (quoted)p++;
    out[n]=0;
    return p;
}

long collect_numeric(char *p) {
    if (*p<'1'||*p>'9') return 0;
    while (*p) {
        if (*p<'0'||*p>'9') return 0;
        p++;
    }
    return 1;
}

long collect_load_classes(void) {
    char lesson[4096];
    char layer[4096];
    char word[4096];
    char lesson_no[4096];
    char *p;
    char *next;
    long n;
    long depth;
    long i;
    long member;
    long active;
    n=collect_read_local("kct/school/CLASS_LIST_1.txt",collect_catalog,COLLECT_LIMIT-1);
    if (n<0) return collect_fail("class list unreadable");
    collect_catalog[n]=0;
    depth=0;
    active=0;
    member=0;
    lesson[0]=0;
    collect_used=1;
    p=collect_catalog;
    while (*p && !collect_problem) {
        next=p;
        while (*next && *next!=10)next++;
        if (*next) {
            *next=0;
            next++;
        }
        p=collect_skip(p);
        if (collect_starts(p,"LESSON ") || active) {
            i=0;
            while (p[i]) {
                if (p[i]=='(')depth++;
                if (depth) {
                    if (p[i]==')')depth--;
                    p[i]=32;
                }
                i++;
            }
            if (collect_starts(p,"LESSON ")) {
                p=collect_token(p+7,lesson_no);
                collect_token(p,lesson);
                if (!collect_equal(lesson_no, "0") && !collect_numeric(lesson_no)) return collect_fail("bad lesson number");
                active=1;
                collect_class_name[0]=0;
            }
            else {
                if (collect_starts(p,"LAYER ")) {
                    p=collect_token(p+6,layer);
                    p=collect_token(p,word);
                    if (!collect_numeric(layer)) return collect_fail("bad layer number");
                    collect_class_name[0]=0;
                    collect_append(collect_class_name,4096,lesson_no);
                    collect_append(collect_class_name,4096," ");
                    collect_append(collect_class_name,4096,lesson);
                    collect_append(collect_class_name,4096," / ");
                    collect_append(collect_class_name,4096,layer);
                    collect_append(collect_class_name,4096," ");
                    collect_append(collect_class_name,4096,word);
                    member=0;
                    if (collect_equal(word,"TO") && collect_equal(collect_skip(p),"FILL"))p=p+collect_length_of(p);
                }
                p=collect_skip(p);
                if (collect_starts(p,"TO FILL"))p=p+collect_length_of(p);
                while (*p && !collect_problem) {
                    p=collect_token(p,word);
                    p=collect_skip(p);
                    if (!word[0]) break;
                    if (collect_rows>=COLLECT_ROWS) return collect_fail("too many class members");
                    member++;
                    collect_label[0]=0;
                    collect_append(collect_label,4096,lesson_no);
                    collect_append(collect_label,4096,".");
                    collect_append(collect_label,4096,layer);
                    collect_append(collect_label,4096,".");
                    collect_number(collect_label,4096,member);
                    collect_addresses[collect_rows]=collect_keep(collect_label);
                    collect_classes[collect_rows]=collect_keep(collect_class_name);
                    collect_names[collect_rows]=collect_keep(word);
                    collect_rows++;
                }
            }
        }
        p=next;
    }
    return collect_rows>0 && !collect_problem;
}

/* A refusal should identify the item even if its first tag is misplaced. */
char collect_bad_name[4096];
void collect_identify(char *p) {
    long n;
    while (*p && !collect_starts(p,"</item>")) {
        if (collect_starts(p,"<name>")) {
            p=p+6;
            n=0;
            while (p[n]>=32 && p[n]<=126 && p[n]!='<' && n<4095) {
                collect_bad_name[n]=p[n];
                n++;
            }
            if (n && collect_starts(p+n,"</name>")) {
                collect_bad_name[n]=0;
                collect_subject=collect_bad_name;
            }
            return;
        }
        p++;
    }
}

long collect_fields(long wrapped) {
    char *begin;
    char *end;
    long i;
    char tag[64];
    if (wrapped) collect_cursor=collect_cursor+6;
    i=0;
    while (i<6) {
        collect_cursor=collect_skip(collect_cursor);
        tag[0]=0;
        collect_append(tag,64,"<");
        collect_append(tag,64,collect_tags[i]);
        collect_append(tag,64,">");
        if (!collect_starts(collect_cursor,tag)) return collect_fail("reason 1: tags out of order");
        begin=collect_cursor+collect_length_of(tag);
        end=begin;
        while (*end && *end!='<')end++;
        tag[0]=0;
        collect_append(tag,64,"</");
        collect_append(tag,64,collect_tags[i]);
        collect_append(tag,64,">");
        if (!collect_starts(end,tag)) return collect_fail("invalid field");
        collect_cursor=end+collect_length_of(tag);
        *end=0;
        if (!*collect_skip(begin)) return collect_fail("empty field");
        if (i==1)collect_subject=begin;
        collect_values[i]=begin;
        i++;
    }
    collect_cursor=collect_skip(collect_cursor);
    if (!wrapped) return !*collect_cursor;
    if (!collect_starts(collect_cursor,"</item>")) return collect_fail("reason 1: item is not exactly the shape (six tags, that order, each once, nothing else)");
    collect_cursor=collect_cursor+7;
    return 1;
}

long collect_lookup(void) {
    long i;
    long known;
    i=0;
    known=0;
    while (i<collect_rows) {
        if (collect_equal(collect_pool+collect_classes[i],collect_values[0])) {
            known=1;
            if (collect_equal(collect_pool+collect_names[i],collect_values[1])) return i;
        }
        i++;
    }
    if (known) {
        collect_label[0]=0;
        collect_append(collect_label,4096,"reason 2: name is not a member of ");
        collect_append(collect_label,4096,collect_values[0]);
        collect_fail(collect_label);
    }
    else collect_fail("reason 2: class is not a layer on the class list");
    return -1;
}
char collect_formatted[COLLECT_LIMIT];

long collect_format_item(void) {
    long i;
    collect_formatted[0]=0;
    i=0;
    while (i<6 && !collect_problem) {
        collect_append(collect_formatted,COLLECT_LIMIT,"<");
        collect_append(collect_formatted,COLLECT_LIMIT,collect_tags[i]);
        collect_append(collect_formatted,COLLECT_LIMIT,">");
        collect_append(collect_formatted,COLLECT_LIMIT,collect_values[i]);
        collect_append(collect_formatted,COLLECT_LIMIT,"</");
        collect_append(collect_formatted,COLLECT_LIMIT,collect_tags[i]);
        collect_append(collect_formatted,COLLECT_LIMIT,">\n");
        i++;
    }
    return !collect_problem;
}

/* ================= COLLECTOR V3: RECIPES, POINTERS, CYCLES, ORDER ================= */

long collect_sight_kind(char *name) {
    if (name[0]=='@') return 0;
    if (collect_ends(name,".card")) return 1;
    if (collect_ends(name,".color")) return 2;
    if (collect_ends(name,".dot")) return 3;
    if (collect_ends(name,".shape")) return 4;
    if (collect_ends(name,".level")) return 5;
    if (collect_ends(name,".word")) return 6;
    return 0;
}

char *collect_kind_ext(long sk) {
    if (sk==1) return ".card";
    if (sk==2) return ".color";
    if (sk==3) return ".dot";
    if (sk==4) return ".shape";
    if (sk==5) return ".level";
    if (sk==6) return ".word";
    return ".ppm";
}

char *collect_kind_word(long sk) {
    if (sk==1) return "card";
    if (sk==2) return "color";
    if (sk==3) return "dot";
    if (sk==4) return "shape";
    if (sk==5) return "level";
    if (sk==6) return "word";
    return "yes";
}

long collect_location(long row,long kind) {
    long sk;
    collect_path[0]=0;
    collect_append(collect_path,4096,"kct/school/library/");
    if (!kind) collect_append(collect_path,4096,"items/");
    if (kind==1) collect_append(collect_path,4096,"sight/");
    if (kind==2) collect_append(collect_path,4096,"sound/");
    collect_append(collect_path,4096,collect_pool+collect_addresses[row]);
    if (!kind) return collect_append(collect_path,4096,".xml");
    if (kind==1) {
        sk=0;
        if (collect_sight_name[row]) sk=collect_sight_kind(collect_pool+collect_sight_name[row]);
        return collect_append(collect_path,4096,collect_kind_ext(sk));
    }
    return collect_append(collect_path,4096,".wav");
}

long collect_remember(long row) {
    collect_canonical[row]=collect_keep(collect_formatted);
    collect_sound_name[row]=collect_keep(collect_values[2]);
    collect_sight_name[row]=collect_keep(collect_values[3]);
    return !collect_problem;
}

long collect_existing(void) {
    long i;
    long n;
    i=0;
    while (i<collect_rows) {
        if (!collect_location(i,0)) return 0;
        n=collect_read_local(collect_path,collect_xml,COLLECT_LIMIT-1);
        if (n!=-2) {
            if (n<0) return collect_fail("cannot read filed item");
            collect_xml[n]=0;
            collect_cursor=collect_xml;
            if (!collect_fields(0) || collect_lookup()!=i || !collect_format_item()) return collect_fail("bad filed item");
            if (collect_length_of(collect_formatted)!=n || !collect_equal(collect_skip(collect_cursor),"")) return collect_fail("bad filed layout");
            if (!collect_remember(i)) return 0;
        }
        i++;
    }
    return 1;
}

long collect_normalize(char *p) {
    long read_at;
    long write_at;
    long first;
    long n;
    long j;
    read_at=0;
    write_at=0;
    while (p[read_at]) {
        while (p[read_at]=='/') read_at++;
        first=read_at;
        while (p[read_at] && p[read_at]!='/') read_at++;
        n=read_at-first;
        if (n==2 && p[first]=='.' && p[first+1]=='.') {
            if (!write_at) return collect_fail("media path escapes package");
            while (write_at && p[write_at-1]!='/') write_at--;
            if (write_at) write_at--;
        }
        else if (n && !(n==1 && p[first]=='.')) {
            if (write_at) {
                p[write_at]='/';
                write_at++;
            }
            j=0;
            while (j<n) {
                p[write_at]=p[first+j];
                write_at++;
                j++;
            }
        }
    }
    p[write_at]=0;
    return 1;
}

char collect_candidate[4096];
char collect_rclean[65536];

long r_fail10(char *fname,long lineno,char *why) {
    collect_label[0]=0;
    collect_append(collect_label,4096,"reason 10: ");
    collect_append(collect_label,4096,fname);
    collect_append(collect_label,4096," line ");
    collect_number(collect_label,4096,lineno);
    collect_append(collect_label,4096,": ");
    collect_append(collect_label,4096,why);
    collect_fail(collect_label);
    return -1;
}

long r_tok(char *s,long *pp,long end,char *dst,long cap) {
    long p;
    long o;
    p=*pp;
    while (p<end && (s[p]==32 || s[p]==9 || s[p]==13)) p++;
    o=0;
    while (p<end && s[p]!=32 && s[p]!=9 && s[p]!=13 && s[p]!=10) {
        if (o>=cap-1) return -1;
        dst[o]=s[p];
        o++;
        p++;
    }
    dst[o]=0;
    *pp=p;
    return o;
}

long r_int(char *tok,long *outv) {
    long i;
    long v;
    if (!tok[0]) return 0;
    i=0;
    v=0;
    while (tok[i]) {
        if (tok[i]<48 || tok[i]>57) return 0;
        v=v*10+(tok[i]-48);
        if (v>1000000) return 0;
        i++;
    }
    *outv=v;
    return 1;
}

long r_is_at(char *tok) {
    if (tok[0]!='@' || !tok[1]) return 0;
    return 1;
}

/* Validate and canonicalize recipe bytes into dst (<= 65535 bytes). Returns length or -1 (reason 10). */
long collect_clean_recipe(long sk,char *fname,char *src,long n,char *dst) {
    long p;
    long lend;
    long lno;
    long o;
    long lp;
    long v1;
    long v2;
    long v3;
    long cnt;
    long got_body;
    long got_size;
    long got_bg;
    long got_text;
    long nchars;
    char t0[64];
    char t1[64];
    char t2[64];
    char t3[64];
    char t4[64];
    char extra[64];

    if (n<=0 || n>=65535) return r_fail10(fname,1,"empty or oversized recipe");
    p=0;
    while (p<n) {
        if ((src[p]<32 && src[p]!=10 && src[p]!=13 && src[p]!=9) || src[p]>126) {
            return r_fail10(fname,1,"non-7-bit or control byte");
        }
        p++;
    }
    dst[0]=0;
    o=0;
    p=0;
    lno=0;
    got_body=0;
    got_size=0;
    got_bg=0;
    got_text=0;
    nchars=0;

    while (p<n) {
        lno++;
        lend=p;
        while (lend<n && src[lend]!=10) lend++;
        lp=p;
        if (r_tok(src,&lp,lend,t0,64)<=0) {
            if (lend>=n-1 && lno>1) { p=lend+1; continue; }
            return r_fail10(fname,lno,"blank line");
        }
        if (lno==1) {
            if (r_tok(src,&lp,lend,t1,64)<=0 || !collect_equal(t1,"1") || r_tok(src,&lp,lend,extra,64)>0) {
                return r_fail10(fname,1,"bad header version");
            }
            if ((sk==1 && !collect_equal(t0,"CARD")) ||
                (sk==2 && !collect_equal(t0,"COLOR")) ||
                (sk==3 && !collect_equal(t0,"DOT")) ||
                (sk==4 && !collect_equal(t0,"SHAPE")) ||
                (sk==5 && !collect_equal(t0,"LEVEL")) ||
                (sk==6 && !collect_equal(t0,"WORD"))) {
                return r_fail10(fname,1,"wrong recipe kind header");
            }
            collect_append(dst,65536,t0);
            collect_append(dst,65536," 1\n");
            p=lend+1;
            continue;
        }

        if (sk==2) { /* COLOR 1 */
            if (got_body) return r_fail10(fname,lno,"extra line in COLOR");
            if (collect_equal(t0,"light")) {
                if (r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,t2,64)<=0 || r_tok(src,&lp,lend,t3,64)<=0 || r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"light expects 3 numbers");
                if (!r_int(t1,&v1) || !r_int(t2,&v2) || !r_int(t3,&v3) || v1>255 || v2>255 || v3>255)
                    return r_fail10(fname,lno,"light RGB out of 0..255");
                collect_append(dst,65536,"light ");
                collect_number(dst,65536,v1); collect_append(dst,65536," ");
                collect_number(dst,65536,v2); collect_append(dst,65536," ");
                collect_number(dst,65536,v3); collect_append(dst,65536,"\n");
                got_body=1;
            }
            else if (collect_equal(t0,"mix")) {
                collect_append(dst,65536,"mix");
                cnt=0;
                while (r_tok(src,&lp,lend,t1,64)>0) {
                    if (!r_is_at(t1)) return r_fail10(fname,lno,"mix requires @address");
                    collect_append(dst,65536," ");
                    collect_append(dst,65536,t1);
                    cnt++;
                }
                if (cnt<1) return r_fail10(fname,lno,"mix requires at least 1 @pointer");
                collect_append(dst,65536,"\n");
                got_body=1;
            }
            else return r_fail10(fname,lno,"unknown COLOR directive");
        }
        else if (sk==3) { /* DOT 1 */
            if (got_body) return r_fail10(fname,lno,"extra line in DOT");
            if (!collect_equal(t0,"radius") || r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,extra,64)>0)
                return r_fail10(fname,lno,"DOT expects radius <r>");
            if (!r_int(t1,&v1) || v1<=0) return r_fail10(fname,lno,"bad radius");
            collect_append(dst,65536,"radius ");
            collect_number(dst,65536,v1);
            collect_append(dst,65536,"\n");
            got_body=1;
        }
        else if (sk==4) { /* SHAPE 1 */
            if (got_body) return r_fail10(fname,lno,"extra line in SHAPE");
            if (!collect_equal(t0,"sides") || r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,extra,64)>0)
                return r_fail10(fname,lno,"SHAPE expects sides <n>");
            if (!r_int(t1,&v1) || v1<3) return r_fail10(fname,lno,"sides must be >= 3");
            collect_append(dst,65536,"sides ");
            collect_number(dst,65536,v1);
            collect_append(dst,65536,"\n");
            got_body=1;
        }
        else if (sk==5) { /* LEVEL 1 */
            if (got_body) return r_fail10(fname,lno,"extra line in LEVEL");
            if (collect_equal(t0,"unit")) {
                if (r_tok(src,&lp,lend,extra,64)>0) return r_fail10(fname,lno,"unit takes no args");
                collect_append(dst,65536,"unit\n");
                got_body=1;
            }
            else if (collect_equal(t0,"repeat")) {
                if (r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,t2,64)<=0 ||
                    r_tok(src,&lp,lend,t3,64)<=0 || r_tok(src,&lp,lend,t4,64)<=0 ||
                    r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"repeat expects 10 @addr along x|y|z");
                if (!collect_equal(t1,"10") || !r_is_at(t2) || !collect_equal(t3,"along"))
                    return r_fail10(fname,lno,"bad repeat syntax");
                if (!collect_equal(t4,"x") && !collect_equal(t4,"y") && !collect_equal(t4,"z"))
                    return r_fail10(fname,lno,"axis must be x, y, or z");
                collect_append(dst,65536,"repeat 10 ");
                collect_append(dst,65536,t2);
                collect_append(dst,65536," along ");
                collect_append(dst,65536,t4);
                collect_append(dst,65536,"\n");
                got_body=1;
            }
            else return r_fail10(fname,lno,"unknown LEVEL directive");
        }
        else if (sk==6) { /* WORD 1 */
            if (collect_equal(t0,"space")) {
                if (r_tok(src,&lp,lend,extra,64)>0) return r_fail10(fname,lno,"space takes no args");
                collect_append(dst,65536,"space\n");
                got_body=1;
            }
            else if (collect_equal(t0,"char")) {
                if (r_tok(src,&lp,lend,t1,64)<=0 || !r_is_at(t1) || r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"char expects @address");
                collect_append(dst,65536,"char ");
                collect_append(dst,65536,t1);
                collect_append(dst,65536,"\n");
                got_body=1;
            }
            else return r_fail10(fname,lno,"WORD expects char @addr or space");
        }
        else if (sk==1) { /* CARD 1 */
            if (collect_equal(t0,"size")) {
                if (got_size || r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,t2,64)<=0 || r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"bad size line");
                if (!r_int(t1,&v1) || !r_int(t2,&v2) || v1<=0 || v2<=0 || v1*v2>349525)
                    return r_fail10(fname,lno,"invalid card size");
                collect_append(dst,65536,"size ");
                collect_number(dst,65536,v1); collect_append(dst,65536," ");
                collect_number(dst,65536,v2); collect_append(dst,65536,"\n");
                got_size=1;
            }
            else if (collect_equal(t0,"background")) {
                if (got_bg || r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,t2,64)<=0 || r_tok(src,&lp,lend,t3,64)<=0 || r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"bad background line");
                if (!r_int(t1,&v1) || !r_int(t2,&v2) || !r_int(t3,&v3) || v1>255 || v2>255 || v3>255)
                    return r_fail10(fname,lno,"background RGB out of range");
                collect_append(dst,65536,"background ");
                collect_number(dst,65536,v1); collect_append(dst,65536," ");
                collect_number(dst,65536,v2); collect_append(dst,65536," ");
                collect_number(dst,65536,v3); collect_append(dst,65536,"\n");
                got_bg=1;
            }
            else if (collect_equal(t0,"dot")) {
                if (!got_size || !got_bg || got_text) return r_fail10(fname,lno,"dot out of order");
                if (r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,t2,64)<=0 ||
                    r_tok(src,&lp,lend,t3,64)<=0 || r_tok(src,&lp,lend,t4,64)<=0 ||
                    r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"dot expects @dot @color cx cy");
                if (!r_is_at(t1) || !r_is_at(t2) || !r_int(t3,&v1) || !r_int(t4,&v2))
                    return r_fail10(fname,lno,"bad dot arguments");
                collect_append(dst,65536,"dot ");
                collect_append(dst,65536,t1); collect_append(dst,65536," ");
                collect_append(dst,65536,t2); collect_append(dst,65536," ");
                collect_number(dst,65536,v1); collect_append(dst,65536," ");
                collect_number(dst,65536,v2); collect_append(dst,65536,"\n");
            }
            else if (collect_equal(t0,"text")) {
                if (!got_size || !got_bg || got_text) return r_fail10(fname,lno,"text out of order");
                if (r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,t2,64)<=0 ||
                    r_tok(src,&lp,lend,t3,64)<=0 || r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"text expects x y middle");
                if (!r_int(t1,&v1) || !r_int(t2,&v2) || !collect_equal(t3,"middle"))
                    return r_fail10(fname,lno,"bad text arguments");
                collect_append(dst,65536,"text ");
                collect_number(dst,65536,v1); collect_append(dst,65536," ");
                collect_number(dst,65536,v2); collect_append(dst,65536," middle\n");
                got_text=1;
            }
            else if (collect_equal(t0,"space")) {
                if (!got_text || r_tok(src,&lp,lend,extra,64)>0) return r_fail10(fname,lno,"bad space line");
                collect_append(dst,65536,"space\n");
                nchars++;
            }
            else if (collect_equal(t0,"char")) {
                if (!got_text || r_tok(src,&lp,lend,t1,64)<=0 || r_tok(src,&lp,lend,extra,64)>0)
                    return r_fail10(fname,lno,"bad char line");
                if (collect_equal(t1,"space")) {
                    collect_append(dst,65536,"space\n");
                }
                else if (r_is_at(t1)) {
                    collect_append(dst,65536,"char ");
                    collect_append(dst,65536,t1);
                    collect_append(dst,65536,"\n");
                }
                else return r_fail10(fname,lno,"char expects @address or space");
                nchars++;
            }
            else return r_fail10(fname,lno,"unknown CARD directive");
        }
        p=lend+1;
    }

    if (sk==1) {
        if (!got_size || !got_bg || !got_text || nchars==0) return r_fail10(fname,lno,"incomplete CARD");
    }
    else {
        if (!got_body) return r_fail10(fname,lno,"incomplete recipe");
    }
    return collect_length_of(dst);
}

long collect_report_media(long row,long kind) {
    long present;
    long sk;
    char *tag;
    char *name;
    if (kind==1) {
        tag="sight";
        name=collect_pool+collect_sight_name[row];
    }
    else {
        tag="sound";
        name=collect_pool+collect_sound_name[row];
    }
    if (collect_equal(name,"none")) {
        collect_append(collect_index_text,COLLECT_LIMIT," | ");
        collect_append(collect_index_text,COLLECT_LIMIT,tag);
        collect_append(collect_index_text,COLLECT_LIMIT," none");
        return !collect_problem;
    }
    if (name[0]=='@') {
        collect_append(collect_index_text,COLLECT_LIMIT," | ");
        collect_append(collect_index_text,COLLECT_LIMIT,tag);
        collect_append(collect_index_text,COLLECT_LIMIT," ");
        collect_append(collect_index_text,COLLECT_LIMIT,name);
        return !collect_problem;
    }
    if (collect_submitted[row] && !collect_staged[row*3+kind]) collect_missing_count++;
    present=collect_available(row,kind);
    if (present<0) return collect_fail("cannot read library");
    collect_append(collect_index_text,COLLECT_LIMIT," | ");
    collect_append(collect_index_text,COLLECT_LIMIT,tag);
    if (present) {
        if (kind==1) {
            sk=collect_sight_kind(name);
            collect_append(collect_index_text,COLLECT_LIMIT," ");
            collect_append(collect_index_text,COLLECT_LIMIT,collect_kind_word(sk));
        }
        else collect_append(collect_index_text,COLLECT_LIMIT," yes");
    }
    else {
        collect_append(collect_index_text,COLLECT_LIMIT," missing");
        collect_append(collect_missing_text,COLLECT_LIMIT,collect_pool+collect_addresses[row]);
        collect_append(collect_missing_text,COLLECT_LIMIT," ");
        collect_append(collect_missing_text,COLLECT_LIMIT,tag);
        collect_append(collect_missing_text,COLLECT_LIMIT," ");
        collect_append(collect_missing_text,COLLECT_LIMIT,name);
        collect_append(collect_missing_text,COLLECT_LIMIT,"\n");
    }
    return !collect_problem;
}


/* ================= COLLECTOR V4: STREAMING ZIP (32 MB+ PACKAGES) ================= */
char collect_znames[262144];
long collect_zoff[8192];
long collect_zok[8192];
long collect_zused;

/* Linked list: ZIP entry idx -> all slots (row*3+kind) referencing idx */
long collect_ehead[8192];
long collect_snext[12288];
long collect_sseen[12288];

/* 4 MB canonical recipe cache across four 1 MB arrays */
char crp0[1048576];
char crp1[1048576];
char crp2[1048576];
char crp3[1048576];
long crp_cur_blk;
long crp_cur_off;
long crp_blk[4096];
long crp_off[4096];
long crp_len[4096];

char *crp_arr(long b) {
    if (b==0) return crp0;
    if (b==1) return crp1;
    if (b==2) return crp2;
    return crp3;
}

long crp_store(long row,char *buf,long n) {
    char *dst;
    long i;
    if (n<0 || n>65536) return -1;
    if (crp_cur_off+n+1>1048576) {
        crp_cur_blk++;
        crp_cur_off=0;
    }
    if (crp_cur_blk>=4) return -1;
    crp_blk[row]=crp_cur_blk;
    crp_off[row]=crp_cur_off;
    crp_len[row]=n;
    dst=crp_arr(crp_cur_blk)+crp_cur_off;
    i=0;
    while (i<n) { dst[i]=buf[i]; i++; }
    dst[n]=0;
    crp_cur_off+=n+1;
    return 0;
}

long collect_index_zip(void) {
    long i;
    long n;
    long j;
    if (collect_entries>8192) return collect_fail("too many zip entries");
    collect_zused=0;
    i=0;
    while (i<collect_entries) {
        collect_zok[i]=0;
        collect_ehead[i]=0;
        collect_zoff[i]=collect_zused;
        if (kzs_name(i,collect_candidate,4096)<0) return collect_fail("bad entry name");
        if (!collect_ends(collect_candidate,"/") && !collect_starts(collect_candidate,"/") && collect_normalize(collect_candidate)) {
            n=collect_length_of(collect_candidate);
            if (collect_zused+n+1>=262144) return collect_fail("zip names too large");
            j=0;
            while (j<=n) { collect_znames[collect_zused+j]=collect_candidate[j]; j++; }
            collect_zused=collect_zused+n+1;
            collect_zok[i]=1;
        }
        i++;
    }
    return 1;
}

/* During Walk 1 (XML scan): only match relative path to ZIP entry index; defer extraction to Walk 2 */
long collect_media(long row,long kind,char *name) {
    long i;
    long slot;
    long prefix;
    if (name[0]=='@') return 1;
    collect_relative[0]=0;
    prefix=collect_length_of(collect_entry);
    while (prefix && collect_entry[prefix-1]!='/') prefix--;
    i=0;
    while (i<prefix) {
        collect_relative[i]=collect_entry[i];
        i++;
    }
    collect_relative[i]=0;
    if (!collect_append(collect_relative,4096,name)) return 0;
    if (name[0]=='/' || !collect_normalize(collect_relative)) return collect_fail("invalid relative path");
    slot=row*3+kind;
    i=0;
    while (i<collect_entries) {
        if (collect_zok[i] && collect_equal(collect_znames+collect_zoff[i],collect_relative)) {
            if (collect_staged[slot] && collect_staged[slot]!=i+1) {
                return collect_fail("different filed media");
            }
            if (!collect_staged[slot]) {
                collect_staged[slot]=i+1;
                collect_snext[slot]=collect_ehead[i];
                collect_ehead[i]=slot+1;
            }
        }
        i++;
    }
    return 1;
}

long collect_scan_items_buf(long n) {
    long i;
    long row;
    char *end;
    collect_xml[n]=0;
    i=0;
    while (i<n) {
        if ((collect_xml[i]<32 && collect_xml[i]!=10 && collect_xml[i]!=13)||collect_xml[i]>126) {
            long start;
            start=i;
            while (start>0 && !collect_starts(collect_xml+start,"<item>")) start--;
            if (collect_starts(collect_xml+start,"<item>")) collect_identify(collect_xml+start+6);
            return collect_fail("reason 7: a byte above 127 or a control byte in an .xml entry");
        }
        i++;
    }
    collect_cursor=collect_xml;
    while (*collect_cursor) {
        if (collect_starts(collect_cursor,"<!--") || collect_starts(collect_cursor,"<![CDATA[")) {
            if (collect_starts(collect_cursor,"<!--")) end="-->";
            else end="]]>";
            while (*collect_cursor && !collect_starts(collect_cursor,end)) collect_cursor++;
            if (!*collect_cursor) return collect_fail("unterminated XML section");
            collect_cursor=collect_cursor+3;
        }
        else if (collect_starts(collect_cursor,"<item>")) {
            collect_subject=collect_entry;
            collect_identify(collect_cursor+6);
            if (!collect_fields(1)) return 0;
            row=collect_lookup();
            if (row<0 || !collect_format_item()) return 0;
            if (collect_canonical[row]) {
                if (!collect_equal(collect_pool+collect_canonical[row],collect_formatted)) {
                    collect_label[0]=0;
                    collect_append(collect_label,4096,"reason 3: address ");
                    collect_append(collect_label,4096,collect_pool+collect_addresses[row]);
                    collect_append(collect_label,4096," already filed with different content (an address is permanent)");
                    return collect_fail(collect_label);
                }
                if (!collect_submitted[row]) collect_same_count++;
            }
            else {
                if (!collect_remember(row)) return 0;
                collect_pending[row*3]=1;
                collect_new_count++;
            }
            collect_submitted[row]=1;
            if (!collect_media(row,1,collect_values[3]) || !collect_media(row,2,collect_values[2])) return 0;
        }
        else collect_cursor++;
    }
    return 1;
}


long collect_available(long row,long kind) {
    long slot;
    long n;
    slot=row*3+kind;
    if (collect_pending[slot]) return 1;
    if (!collect_location(row,kind)) return -1;
    n=collect_read_local(collect_path,collect_prior,COLLECT_LIMIT);
    if (n==-2) return 0;
    if (n<0) return -1;
    return 1;
}

char collect_sums[393216];
long collect_held[12288];

/* Walk 2: stream all referenced media entries in one forward pass, validate, hash, and cache recipes */
long collect_validate_media(void) {
    long k;
    long idx;
    long cur;
    long slot;
    long row;
    long kind;
    long sk;
    long raw_n;
    long n;
    long prev;
    long j;
    char *name;
    char *bufp;

    crp_cur_blk=0;
    crp_cur_off=0;
    k=0;
    while (k<collect_rows) { crp_len[k]=-1; k++; }

    if (kzs_walk_begin(collect_package)<0) return collect_fail("unreadable package");
    k=0;
    while (k<collect_entries) {
        idx=kzs_walk_order(k);
        if (collect_ehead[idx]>0) {
            raw_n=kzs_walk_read_mem(idx,collect_bytes,COLLECT_LIMIT);
            if (raw_n<0) { kzs_walk_end(); return collect_fail("bad media entry"); }
            cur=collect_ehead[idx];
            while (cur>0) {
                slot=cur-1;
                row=slot/3;
                kind=slot%3;
                collect_subject=collect_pool+collect_names[row];
                if (kind==1) name=collect_pool+collect_sight_name[row];
                else name=collect_pool+collect_sound_name[row];
                sk=0;
                if (kind==1) sk=collect_sight_kind(name);
                n=raw_n;
                bufp=collect_bytes;
                if (kind==1 && sk==0 && (n<2 || !collect_match(collect_bytes,"P6",2))) {
                    kzs_walk_end();
                    return collect_fail("reason 5: sight file is not a raw PPM (first two bytes P6)");
                }
                if (kind==1 && sk>0) {
                    n=collect_clean_recipe(sk,name,collect_bytes,raw_n,collect_rclean);
                    if (n<0) { kzs_walk_end(); return 0; }
                    bufp=collect_rclean;
                }
                if (kind==2 && (n<12 || !collect_match(collect_bytes,"RIFF",4) || !collect_match(collect_bytes+8,"WAVE",4))) {
                    kzs_walk_end();
                    return collect_fail("invalid WAV");
                }
                if (!collect_location(row,kind)) { kzs_walk_end(); return 0; }
                prev=collect_read_local(collect_path,collect_prior,COLLECT_LIMIT);
                if (prev==-2) {
                    collect_pending[slot]=1;
                    collect_file_count++;
                    collect_held[slot]=2;
                }
                else if (prev!=n || !collect_match(collect_prior,bufp,n)) {
                    kzs_walk_end();
                    return collect_fail("different filed media");
                }
                else {
                    collect_held[slot]=1;
                }
                kct_sha256(bufp,n,collect_sums+slot*32);
                if (kind==1 && sk>0) {
                    if (crp_store(row,bufp,n)<0) { kzs_walk_end(); return collect_fail("recipe cache full"); }
                }
                cur=collect_snext[slot];
            }
        }
        k++;
    }
    kzs_walk_end();
    return 1;
}

long collect_slot_bytes(long slot,char *dst) {
    long row;
    long kind;
    long sk;
    long n;
    long i;
    char *src;
    row=slot/3;
    kind=slot%3;
    if (kind==1 && crp_len[row]>=0) {
        n=crp_len[row];
        src=crp_arr(crp_blk[row])+crp_off[row];
        i=0;
        while (i<n) { dst[i]=src[i]; i++; }
        return n;
    }
    if (collect_pending[slot]) {
        n=kzs_get_mem(collect_package,collect_staged[slot]-1,dst,COLLECT_LIMIT);
        if (n<0) return -1;
        if (kind==1 && collect_sight_name[row]) {
            sk=collect_sight_kind(collect_pool+collect_sight_name[row]);
            if (sk>0) {
                n=collect_clean_recipe(sk,collect_pool+collect_sight_name[row],dst,n,collect_rclean);
                if (n<0) return -1;
                sk=0;
                while (sk<n) { dst[sk]=collect_rclean[sk]; sk++; }
            }
        }
        return n;
    }
    if (!collect_location(row,kind)) return -1;
    return collect_read_local(collect_path,dst,COLLECT_LIMIT);
}

long collect_copies(void) {
    long s;
    long t;
    long n;
    long m;
    s=0;
    while (s<collect_rows*3) {
        if ((s%3) && collect_held[s]==0) {
            n=collect_slot_bytes(s,collect_bytes);
            if (n>=0) {
                collect_held[s]=1;
                kct_sha256(collect_bytes,n,collect_sums+s*32);
            }
            else if (n!=-2) return -1;
        }
        s++;
    }
    s=0;
    while (s<collect_rows*3) {
        t=0;
        while (collect_held[s]==2 && t<collect_rows*3) {
            if (t!=s && (collect_held[t]==1 || (collect_held[t]==2 && t<s)) && collect_match(collect_sums+s*32,collect_sums+t*32,32)) {
                n=collect_slot_bytes(s,collect_bytes);
                m=collect_slot_bytes(t,collect_prior);
                if (n<0 || m<0) return -1;
                if (n==m && collect_match(collect_bytes,collect_prior,n)) {
                    collect_subject=collect_pool+collect_names[s/3];
                    collect_label[0]=0;
                    collect_append(collect_label,4096,"reason 8: the same bytes are already stored at ");
                    collect_append(collect_label,4096,collect_pool+collect_addresses[t/3]);
                    if (t%3==1) collect_append(collect_label,4096," sight");
                    else collect_append(collect_label,4096," sound");
                    collect_append(collect_label,4096," - store it once and point to it with @");
                    collect_append(collect_label,4096,collect_pool+collect_addresses[t/3]);
                    collect_fail(collect_label);
                    return 0;
                }
            }
            t++;
        }
        s++;
    }
    return 1;
}

long collect_before(long a,long b) {
    char *x;
    char *y;
    long u;
    long v;
    x=collect_pool+collect_addresses[a];
    y=collect_pool+collect_addresses[b];
    while (*x && *y) {
        u=0;
        while (*x>='0' && *x<='9') { u=u*10+*x-'0'; x++; }
        v=0;
        while (*y>='0' && *y<='9') { v=v*10+*y-'0'; y++; }
        if (u!=v) return u<v;
        if (*x=='.') x++;
        if (*y=='.') y++;
    }
    return *y!=0;
}

long collect_is_prenatal(char *addr) {
    long v;
    if ((addr[0]=='D' || addr[0]=='L') && addr[1]=='0' && addr[2]=='0' && addr[3]>='1' && addr[3]<='4' && !addr[4]) return 1;
    if (addr[0]=='S' && r_int(addr+1,&v)) {
        if ((v>=1 && v<=4) || (v>=101 && v<=137)) return 1;
    }
    return 0;
}

long collect_find_addr(char *addr) {
    long t;
    t=0;
    while (t<collect_rows) {
        if (collect_equal(collect_pool+collect_addresses[t],addr)) return t;
        t++;
    }
    return -1;
}

/* Cycle check for a recipe starting at start_row (DFS depth <= 16) */
long collect_vis[4096];
long collect_check_cycle(long row,long depth) {
    char rbuf[65536];
    long n;
    long sk;
    long p;
    long lend;
    long lp;
    long t;
    char tok[64];
    if (depth>16) return 1;
    if (!collect_sight_name[row]) return 0;
    sk=collect_sight_kind(collect_pool+collect_sight_name[row]);
    if (sk==0) return 0;
    n=collect_slot_bytes(row*3+1,rbuf);
    if (n<=0) return 0;
    rbuf[n]=0;
    collect_vis[row]=1;
    p=0;
    while (p<n) {
        lend=p;
        while (lend<n && rbuf[lend]!=10) lend++;
        lp=p;
        while (r_tok(rbuf,&lp,lend,tok,64)>0) {
            if (tok[0]=='@' && tok[1] && !collect_is_prenatal(tok+1)) {
                t=collect_find_addr(tok+1);
                if (t>=0) {
                    if (collect_vis[t]) {
                        collect_vis[row]=0;
                        return 1;
                    }
                    if (collect_check_cycle(t,depth+1)) {
                        collect_vis[row]=0;
                        return 1;
                    }
                }
            }
        }
        p=lend+1;
    }
    collect_vis[row]=0;
    return 0;
}

/* Check all @pointers in item tags (reason 9 + reason 13) and inside recipes (reason 11, 12, 13) */
long collect_pointers(void) {
    long row;
    long kind;
    long t;
    long present;
    long sk;
    long tsk;
    long req_sk;
    long n;
    long p;
    long lend;
    long lp;
    long tok_i;
    char *name;
    char *fname;
    char t0[64];
    char tok[64];

    /* 1. Item-level @pointers in <sight> and <sound> */
    row=0;
    while (row<collect_rows) {
        kind=1;
        while (collect_submitted[row] && kind<3) {
            if (kind==1) name=collect_pool+collect_sight_name[row];
            else name=collect_pool+collect_sound_name[row];
            if (name[0]=='@') {
                if (!collect_is_prenatal(name+1)) {
                    t=collect_find_addr(name+1);
                    present=0;
                    if (t>=0 && (collect_submitted[t] || collect_canonical[t])) {
                        if (kind==1 && collect_sight_name[t] && !collect_equal(collect_pool+collect_sight_name[t],"none")) present=1;
                        if (kind==2 && collect_sound_name[t] && !collect_equal(collect_pool+collect_sound_name[t],"none")) present=1;
                    }
                    if (!present) {
                        collect_subject=collect_pool+collect_names[row];
                        collect_label[0]=0;
                        collect_append(collect_label,4096,"reason 9: pointer ");
                        collect_append(collect_label,4096,name);
                        collect_append(collect_label,4096," does not resolve");
                        collect_fail(collect_label);
                        return 0;
                    }
                    if (!collect_before(t,row)) {
                        collect_subject=collect_pool+collect_names[row];
                        collect_label[0]=0;
                        collect_append(collect_label,4096,"reason 13: ");
                        collect_append(collect_label,4096,collect_pool+collect_addresses[row]);
                        collect_append(collect_label,4096," points ahead at ");
                        collect_append(collect_label,4096,name+1);
                        collect_append(collect_label,4096," - taught out of order");
                        collect_fail(collect_label);
                        return 0;
                    }
                }
            }
            kind++;
        }
        row++;
    }

    /* 2. Recipe-internal @pointers: resolve (reason 11), cycles (reason 12), order (reason 13) */
    row=0;
    while (row<collect_rows) {
        if (collect_submitted[row] && collect_sight_name[row]) {
            fname=collect_pool+collect_sight_name[row];
            sk=collect_sight_kind(fname);
            if (sk>0 && collect_available(row,1)==1) {
                n=collect_slot_bytes(row*3+1,collect_bytes);
                if (n<=0) return -1;
                collect_bytes[n]=0;

                /* First verify every @pointer resolves to the right sight kind (reason 11) */
                p=0;
                while (p<n) {
                    lend=p;
                    while (lend<n && collect_bytes[lend]!=10) lend++;
                    lp=p;
                    if (r_tok(collect_bytes,&lp,lend,t0,64)>0) {
                        tok_i=0;
                        while (r_tok(collect_bytes,&lp,lend,tok,64)>0) {
                            tok_i++;
                            if (tok[0]=='@' && tok[1] && !collect_is_prenatal(tok+1)) {
                                req_sk=-1;
                                if (sk==2 && collect_equal(t0,"mix")) req_sk=2;
                                else if (sk==5 && collect_equal(t0,"repeat")) req_sk=5;
                                else if (sk==6 && collect_equal(t0,"char")) req_sk=0;
                                else if (sk==1 && collect_equal(t0,"char")) req_sk=0;
                                else if (sk==1 && collect_equal(t0,"dot") && tok_i==1) req_sk=3;
                                else if (sk==1 && collect_equal(t0,"dot") && tok_i==2) req_sk=2;
                                t=collect_find_addr(tok+1);
                                present=0;
                                if (t>=0 && collect_available(t,1)==1 && collect_sight_name[t]) {
                                    tsk=collect_sight_kind(collect_pool+collect_sight_name[t]);
                                    if (req_sk<0 || tsk==req_sk) present=1;
                                }
                                if (!present) {
                                    collect_subject=collect_pool+collect_names[row];
                                    collect_label[0]=0;
                                    collect_append(collect_label,4096,"reason 11: ");
                                    collect_append(collect_label,4096,fname);
                                    collect_append(collect_label,4096," points at ");
                                    collect_append(collect_label,4096,tok+1);
                                    collect_append(collect_label,4096,", which does not resolve");
                                    collect_fail(collect_label);
                                    return 0;
                                }
                            }
                        }
                    }
                    p=lend+1;
                }

                /* Next check cycles (reason 12) BEFORE order so mutual cycles report reason 12 */
                if (collect_check_cycle(row,0)) {
                    collect_subject=collect_pool+collect_names[row];
                    collect_label[0]=0;
                    collect_append(collect_label,4096,"reason 12: ");
                    collect_append(collect_label,4096,fname);
                    collect_append(collect_label,4096," has a pointer cycle");
                    collect_fail(collect_label);
                    return 0;
                }

                /* Finally check backward-only learning order (reason 13) */
                p=0;
                while (p<n) {
                    lend=p;
                    while (lend<n && collect_bytes[lend]!=10) lend++;
                    lp=p;
                    while (r_tok(collect_bytes,&lp,lend,tok,64)>0) {
                        if (tok[0]=='@' && tok[1] && !collect_is_prenatal(tok+1)) {
                            t=collect_find_addr(tok+1);
                            if (t>=0 && !collect_before(t,row)) {
                                collect_subject=collect_pool+collect_names[row];
                                collect_label[0]=0;
                                collect_append(collect_label,4096,"reason 13: ");
                                collect_append(collect_label,4096,fname);
                                collect_append(collect_label,4096," points ahead at ");
                                collect_append(collect_label,4096,tok+1);
                                collect_append(collect_label,4096," - taught out of order");
                                collect_fail(collect_label);
                                return 0;
                            }
                        }
                    }
                    p=lend+1;
                }
            }
        }
        row++;
    }
    return 1;
}

long collect_reports(void) {
    char *alphabet;
    long i;
    long j;
    long b;
    char *item;
    long order[4096];
    long count;
    long pos;
    count=0;
    i=0;
    while (i<collect_rows) {
        if (collect_canonical[i]) {
            pos=count;
            while (pos && collect_before(i,order[pos-1])) {
                order[pos]=order[pos-1];
                pos--;
            }
            order[pos]=i;
            count++;
        }
        i++;
    }
    alphabet="0123456789abcdef";
    pos=0;
    while (pos<count) {
        i=order[pos];
        item=collect_pool+collect_canonical[i];
        kct_sha256(item,collect_length_of(item),collect_digest);
        j=0;
        while (j<32) {
            b=collect_digest[j]&255;
            collect_hex[2*j]=alphabet[b/16];
            collect_hex[2*j+1]=alphabet[b%16];
            j++;
        }
        collect_append(collect_index_text,COLLECT_LIMIT,collect_pool+collect_addresses[i]);
        collect_append(collect_index_text,COLLECT_LIMIT," | ");
        collect_append(collect_index_text,COLLECT_LIMIT,collect_pool+collect_classes[i]);
        collect_append(collect_index_text,COLLECT_LIMIT," | ");
        collect_append(collect_index_text,COLLECT_LIMIT,collect_pool+collect_names[i]);
        if (!collect_report_media(i,1)||!collect_report_media(i,2)) return 0;
        collect_append(collect_index_text,COLLECT_LIMIT," | ");
        collect_append(collect_index_text,COLLECT_LIMIT,collect_hex);
        collect_append(collect_index_text,COLLECT_LIMIT,"\n");
        if (collect_problem) return 0;
        pos++;
    }
    return 1;
}


/* Walk 3: commit pending item XMLs, then stream pending media entries in one forward pass */
long collect_commit_files(void) {
    long row;
    long kind;
    long k;
    long idx;
    long cur;
    long slot;
    long sk;
    long raw_n;
    long n;
    long need;
    char *src;
    char *name;

    row=0;
    while (row<collect_rows) {
        if (collect_pending[row*3]) {
            if (!collect_location(row,0)) return 0;
            src=collect_pool+collect_canonical[row];
            n=collect_length_of(src);
            if (!collect_save(collect_path,src,n,193)) return 0;
        }
        row++;
    }

    if (kzs_walk_begin(collect_package)<0) return 0;
    k=0;
    while (k<collect_entries) {
        idx=kzs_walk_order(k);
        cur=collect_ehead[idx];
        need=0;
        while (cur>0) {
            if (collect_pending[cur-1]) need=1;
            cur=collect_snext[cur-1];
        }
        if (need) {
            raw_n=kzs_walk_read_mem(idx,collect_bytes,COLLECT_LIMIT);
            if (raw_n<0) { kzs_walk_end(); return 0; }
            cur=collect_ehead[idx];
            while (cur>0) {
                slot=cur-1;
                if (collect_pending[slot]) {
                    row=slot/3;
                    kind=slot%3;
                    if (!collect_location(row,kind)) { kzs_walk_end(); return 0; }
                    src=collect_bytes;
                    n=raw_n;
                    if (kind==1 && collect_sight_name[row]) {
                        name=collect_pool+collect_sight_name[row];
                        sk=collect_sight_kind(name);
                        if (sk>0) {
                            n=collect_clean_recipe(sk,name,collect_bytes,raw_n,collect_rclean);
                            if (n<0) { kzs_walk_end(); return 0; }
                            src=collect_rclean;
                        }
                    }
                    if (!collect_save(collect_path,src,n,193)) { kzs_walk_end(); return 0; }
                }
                cur=collect_snext[slot];
            }
        }
        k++;
    }
    kzs_walk_end();
    if (!collect_save("kct/school/library/LIBRARY_INDEX.txt",collect_index_text,collect_length_of(collect_index_text),577)) return 0;
    return collect_save("kct/school/library/MISSING.txt",collect_missing_text,collect_length_of(collect_missing_text),577);
}

long collect_refused(void) {
    char line[16384];
    long i;
    line[0]=0;
    i=collect_length_of(collect_package);
    while (i && collect_package[i-1]!='/') i--;
    collect_append(line,16384,collect_package+i);
    collect_append(line,16384," | ");
    collect_append(line,16384,collect_subject);
    collect_append(line,16384," | ");
    collect_append(line,16384,collect_problem);
    collect_append(line,16384,"\n");
    i=0;
    while (line[i+1]) {
        if (line[i]==10 || line[i]==13) line[i]=32;
        i++;
    }
    if (!collect_save("kct/school/library/REFUSED.txt",line,collect_length_of(line),577)) return 2;
    return 1;
}

int main(void) {
    struct kct_obj arg;
    long i;
    long idx;
    long n;
    char summary[256];
    collect_tags[0]="class";
    collect_tags[1]="name";
    collect_tags[2]="sound";
    collect_tags[3]="sight";
    collect_tags[4]="context";
    collect_tags[5]="description";
    arg.base=collect_package;
    arg.cap=4096;
    if (kct_argc()!=2 || kct_arg(1,&arg)<=0 || collect_package[0]!='/') return 2;
    collect_subject="package";
    if (!collect_load_classes() || !collect_existing()) return 2;
    collect_entries=kzs_open(collect_package);
    if (collect_entries<0) {
        collect_fail("invalid package");
        return collect_refused();
    }
    if (!collect_index_zip()) return collect_refused();
    /* Walk 1: scan all .xml entries in ascending offset order */
    if (kzs_walk_begin(collect_package)<0) {
        collect_fail("unreadable package");
        return collect_refused();
    }
    i=0;
    while (i<collect_entries) {
        idx=kzs_walk_order(i);
        collect_subject=collect_entry;
        if (kzs_name(idx,collect_entry,4096)<0) {
            kzs_walk_end();
            collect_fail("bad entry name");
            return collect_refused();
        }
        if (collect_ends(collect_entry,".xml")) {
            n=kzs_walk_read_mem(idx,collect_xml,COLLECT_LIMIT-1);
            if (n<0) {
                kzs_walk_end();
                collect_fail("bad XML entry");
                return collect_refused();
            }
            if (!collect_scan_items_buf(n)) {
                kzs_walk_end();
                return collect_refused();
            }
        }
        i++;
    }
    kzs_walk_end();
    /* Walk 2: validate media, hash, and cache recipes */
    if (!collect_validate_media()) return collect_refused();
    i=collect_copies();
    if (i<0) return 2;
    if (!i) return collect_refused();
    i=collect_pointers();
    if (i<0) return 2;
    if (!i) return collect_refused();
    if (!collect_reports() || !collect_commit_files()) return 2;
    summary[0]=0;
    collect_append(summary,256,"collected ");
    collect_number(summary,256,collect_new_count);
    collect_append(summary,256," new, ");
    collect_number(summary,256,collect_same_count);
    collect_append(summary,256," same, ");
    collect_number(summary,256,collect_file_count);
    if (collect_file_count==1) collect_append(summary,256," file added, ");
    else collect_append(summary,256," files added, ");
    collect_number(summary,256,collect_missing_count);
    collect_append(summary,256," missing\n");
    if (!collect_write_all(1,summary,collect_length_of(summary))) return 2;
    return 0;
}
