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
char collect_archive[COLLECT_LIMIT];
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
long collect_archive_size;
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
                if (!collect_numeric(lesson_no)) return collect_fail("bad lesson number");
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

long collect_location(long row,long kind) {
    collect_path[0]=0;
    collect_append(collect_path,4096,"kct/school/library/");
    if (!kind)collect_append(collect_path,4096,"items/");
    if (kind==1)collect_append(collect_path,4096,"sight/");
    if (kind==2)collect_append(collect_path,4096,"sound/");
    collect_append(collect_path,4096,collect_pool+collect_addresses[row]);
    if (!kind) return collect_append(collect_path,4096,".xml");
    if (kind==1) return collect_append(collect_path,4096,".ppm");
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
/* Resolve dot components within the package, never against host paths. */

long collect_normalize(char *p) {
    long read_at;
    long write_at;
    long first;
    long n;
    long j;
    read_at=0;
    write_at=0;
    while (p[read_at]) {
        while (p[read_at]=='/')read_at++;
        first=read_at;
        while (p[read_at] && p[read_at]!='/')read_at++;
        n=read_at-first;
        if (n==2 && p[first]=='.' && p[first+1]=='.') {
            if (!write_at) return collect_fail("media path escapes package");
            while (write_at && p[write_at-1]!='/')write_at--;
            if (write_at)write_at--;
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

long collect_media(long row,long kind,char *name) {
    long i;
    long n;
    long prev;
    long slot;
    long prefix;
    /* A pointer @<address> names a file already stored; it is resolved after the whole package is read. */
    if (name[0]=='@') return 1;
    collect_relative[0]=0;
    prefix=collect_length_of(collect_entry);
    while (prefix && collect_entry[prefix-1]!='/')prefix--;
    i=0;
    while (i<prefix) {
        collect_relative[i]=collect_entry[i];
        i++;
    }
    collect_relative[i]=0;
    if (!collect_append(collect_relative,4096,name)) return 0;
    if (name[0]=='/' || !collect_normalize(collect_relative)) return collect_fail("invalid relative path");
    i=0;
    slot=row*3+kind;
    while (i<collect_entries) {
        if (kz_name(collect_archive,collect_archive_size,i,collect_candidate,4096)<0) return collect_fail("bad entry name");
        if (!collect_ends(collect_candidate,"/") && !collect_starts(collect_candidate,"/") && collect_normalize(collect_candidate) && collect_equal(collect_candidate,collect_relative)) {
            n=kz_get(collect_archive,collect_archive_size,i,collect_bytes,COLLECT_LIMIT);
            if (n<0) return collect_fail("bad media entry");
            if (kind==1 && (n<2 || !collect_match(collect_bytes,"P6",2))) return collect_fail("reason 5: sight file is not a raw PPM (first two bytes P6)");
            if (kind==2 && (n<12 || !collect_match(collect_bytes,"RIFF",4) || !collect_match(collect_bytes+8,"WAVE",4))) return collect_fail("invalid WAV");
            if (collect_staged[slot]) {
                prev=kz_get(collect_archive,collect_archive_size,collect_staged[slot]-1,collect_prior,COLLECT_LIMIT);
            }
            else {
                if (!collect_location(row,kind)) return 0;
                prev=collect_read_local(collect_path,collect_prior,COLLECT_LIMIT);
            }
            if (prev==-2) {
                collect_pending[slot]=1;
                collect_file_count++;
            }
            else if (prev!=n || !collect_match(collect_prior,collect_bytes,n)) return collect_fail("different filed media");
            collect_staged[slot]=i+1;
        }
        i++;
    }
    return 1;
}

long collect_scan_items(long entry_no) {
    long n;
    long i;
    long row;
    char *end;
    n=kz_get(collect_archive,collect_archive_size,entry_no,collect_xml,COLLECT_LIMIT-1);
    if (n<0) return collect_fail("bad XML entry");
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
            if (collect_starts(collect_cursor,"<!--"))end="-->";
            else end="]]>";
            while (*collect_cursor && !collect_starts(collect_cursor,end))collect_cursor++;
            if (!*collect_cursor) return collect_fail("unterminated XML section");
            collect_cursor=collect_cursor+3;
        }
        else if (collect_starts(collect_cursor,"<item>")) {
            collect_subject=collect_entry;
            collect_identify(collect_cursor+6);
            if (!collect_fields(1)) return 0;
            row=collect_lookup();
            if (row<0 || !collect_format_item()) return 0;
            collect_submitted[row]=1;
            if (collect_canonical[row]) {
                if (!collect_equal(collect_pool+collect_canonical[row],collect_formatted)) {
                    if (collect_pending[row*3]) return collect_fail("reason 4: different content for repeated address");
                    collect_label[0]=0;
                    collect_append(collect_label,4096,"reason 3: address ");
                    collect_append(collect_label,4096,collect_pool+collect_addresses[row]);
                    collect_append(collect_label,4096," already filed with different content (an address is permanent)");
                    return collect_fail(collect_label);
                }
                collect_same_count++;
            }
            else {
                if (!collect_remember(row)) return 0;
                collect_pending[row*3]=1;
                collect_new_count++;
            }
            if (!collect_media(row,1,collect_values[3]) || !collect_media(row,2,collect_values[2])) return 0;
        }
        else {
            if (collect_starts(collect_cursor,"</item>") || (collect_starts(collect_cursor,"<item") && (collect_white(collect_cursor[5]) || collect_cursor[5]=='/'))) return collect_fail("invalid item tag");
            collect_cursor++;
        }
    }
    return 1;
}

long collect_available(long row,long kind) {
    long fd;
    if (collect_staged[row*3+kind]) return 1;
    if (!collect_location(row,kind)) return -1;
    fd=sys_open(collect_path,0,0);
    if (fd==-2) return 0;
    if (fd<0 || sys_close(fd)<0) return -1;
    return 1;
}

long collect_report_media(long row,long kind) {
    long present;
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
    if (name[0]=='@') {
        collect_append(collect_index_text,COLLECT_LIMIT," | ");
        collect_append(collect_index_text,COLLECT_LIMIT,tag);
        collect_append(collect_index_text,COLLECT_LIMIT," ");
        collect_append(collect_index_text,COLLECT_LIMIT,name);
        return !collect_problem;
    }
    /* Console counts this package; MISSING.txt describes the whole library. */
    if (collect_submitted[row] && !collect_staged[row*3+kind]) collect_missing_count++;
    present=collect_available(row,kind);
    if (present<0) return collect_fail("cannot read library");
    collect_append(collect_index_text,COLLECT_LIMIT," | ");
    collect_append(collect_index_text,COLLECT_LIMIT,tag);
    if (present)collect_append(collect_index_text,COLLECT_LIMIT," yes");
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

/* Everything is a pointer: no file's bytes are stored twice. Slot = row*3+kind (kind 1 sight, 2 sound). */
char collect_sums[393216];
long collect_held[12288];

/* The bytes a slot will hold once this package is filed: from the package if it files it, else the library. */
long collect_slot_bytes(long slot,char *dst) {
    if (collect_pending[slot]) return kz_get(collect_archive,collect_archive_size,collect_staged[slot]-1,dst,COLLECT_LIMIT);
    if (!collect_location(slot/3,slot%3)) return -1;
    return collect_read_local(collect_path,dst,COLLECT_LIMIT);
}

/* 1 no copy, 0 refused (reason 8), -1 error. Found by sha256, every match confirmed byte for byte. */
long collect_copies(void) {
    long s;
    long t;
    long n;
    long m;
    s=0;
    while (s<collect_rows*3) {
        collect_held[s]=0;
        if (s%3) {
            n=collect_slot_bytes(s,collect_bytes);
            if (n>=0) {
                collect_held[s]=1;
                if (collect_pending[s]) collect_held[s]=2;
                kct_sha256(collect_bytes,n,collect_sums+s*32);
            }
            else if (n!=-2 || collect_pending[s]) return -1;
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

/* 1 every pointer of this package resolves, 0 refused (reason 9), -1 error. A pointer resolves to a FILE of its
 * kind at that address, in the library or in this package - never to another pointer. */
long collect_pointers(void) {
    long row;
    long kind;
    long t;
    long present;
    char *name;
    row=0;
    while (row<collect_rows) {
        kind=1;
        while (collect_submitted[row] && kind<3) {
            if (kind==1) name=collect_pool+collect_sight_name[row];
            else name=collect_pool+collect_sound_name[row];
            if (name[0]=='@') {
                t=0;
                while (t<collect_rows && !collect_equal(collect_pool+collect_addresses[t],name+1)) t++;
                present=0;
                if (t<collect_rows) present=collect_available(t,kind);
                if (present<0) return -1;
                if (!present) {
                    collect_subject=collect_pool+collect_names[row];
                    collect_label[0]=0;
                    collect_append(collect_label,4096,"reason 9: pointer ");
                    collect_append(collect_label,4096,name);
                    collect_append(collect_label,4096," does not resolve");
                    collect_fail(collect_label);
                    return 0;
                }
            }
            kind++;
        }
        row++;
    }
    return 1;
}

/* Address order is the order of learning: each dotted part compared as a number (1.1.3 before 1.1.10). */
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
        {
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
        }
        pos++;
    }
    return 1;
}

long collect_commit_files(void) {
    long row;
    long kind;
    long n;
    char *src;
    long slot;
    row=0;
    while (row<collect_rows) {
        kind=0;
        while (kind<3) {
            slot=row*3+kind;
            if (collect_pending[slot]) {
                if (!collect_location(row,kind)) return 0;
                if (kind) {
                    src=collect_bytes;
                    n=kz_get(collect_archive,collect_archive_size,collect_staged[slot]-1,src,COLLECT_LIMIT);
                }
                else {
                    src=collect_pool+collect_canonical[row];
                    n=collect_length_of(src);
                }
                if (n<0 || !collect_save(collect_path,src,n,193)) return 0;
            }
            kind++;
        }
        row++;
    }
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
        if (line[i]==10 || line[i]==13)line[i]=32;
        i++;
    }
    if (!collect_save("kct/school/library/REFUSED.txt",line,collect_length_of(line),577)) return 2;
    return 1;
}
int main(void) {
    struct kct_obj arg;
    long i;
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
    collect_archive_size=kz_load(collect_package,collect_archive,COLLECT_LIMIT);
    if (collect_archive_size<0) {
        collect_fail("unreadable package");
        return collect_refused();
    }
    collect_entries=kz_count(collect_archive,collect_archive_size);
    if (collect_entries<0) {
        collect_fail("invalid package");
        return collect_refused();
    }
    i=0;
    while (i<collect_entries) {
        collect_subject=collect_entry;
        if (kz_name(collect_archive,collect_archive_size,i,collect_entry,4096)<0) {
            collect_fail("bad entry name");
            return collect_refused();
        }
        if (collect_ends(collect_entry,".xml") && !collect_scan_items(i)) return collect_refused();
        i++;
    }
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
