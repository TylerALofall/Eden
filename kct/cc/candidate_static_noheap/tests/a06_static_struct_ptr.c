struct pair { int a; int b; };
static struct pair *id_pair(struct pair *p) { return p; }
int main(void) { struct pair x; struct pair *q; x.a = 11; x.b = 22; q = id_pair(&x); return q->a + q->b; }
