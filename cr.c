int gcd(int a, int b)
{
	while (a %= b)
		a ^= b, b ^= a, a ^= b;
	return b;
}

/* a, b (c = 1), gcd(a, b) = 1

A, B, r
A = a, B = 0, r = b

$:
[A%b = 1] => n = A%(a*b)
else [r%(A%b) = 1] => n = ((B + r/(A%b)*A)*(a - 1) + a)%(a*b)
else
	B = B + r/(A%b)*A
	r = (B/b + 1)*b%a
	A = A + ((A%b)/r)*B
	goto $ */

/* c = k*gcd(a, b)
	shrink remainder until it is divisor of c */
__int64 g(int a, int b, int c)
{
	__int64  A = a, B = 0;

	for (;;) {
		if (!(c%(A%b)))
			return A * (c/(A%b));
		if (!(c%((b - B%b)%(A%b))))
			/* k*a + r = q*b
			   k*a (+ r: deficiency)
			   ...
			   k*a (+ r)
			   a-1 rows, then + r*a: (a-1)*k*a + a*r = n*a = m*b + r */
			return ((B + ((b - B%b)/(A%b))*A)*(a - 1) + a*((b - B%b)%(A%b)))*(c/((b - B%b)%(A%b)));
		B += (b - B%b)/(A%b)*A;
		A += (A%b)/(b - B%b)*B;
	}
}

/* This is easily extended, see func. h below.

The n%a = 0 serves the purpose of easing the search for an n such that, in addition, n%b = rb.
For example, one can also find an m such that m%b = 0 and m%a = ra, then (m+n)%a = ra, (m+n)%b = rb.
Suppose a further c and put rc' = rc - (n+m)%c (or rc' = c-((n+m)%c-rc)). If rc' = k*gcd(a*b, c), it suffices to find a p such that p%(a*b) = 0, p%c = rc'.
Then (n+m+p)%a = ra, (n+m+p)%b = rb and (n+m+p)%c = rc.

One continues this procedure as much as he wants (introducing the proper integers d, e, f and so on). */

/* simpler */
__int64 g2(__int64 a, int b, int c)
{
	int i, j = b;
	__int64 B = 0;

	for (;;) {
		if (!(c%(i = a%b)))
			return c/i*a;
		B += j/i*a;
		if (!((b - c)%(j = b - B%b)))
			return (b - c)/j*B;
		a += i/j*B;
	}
}

__int64 h(int ara[])
{
	int i;
	__int64 a = ara[0], n = ara[1];

	ara += 2;
	while (ara[0] > 0) {
		i = ara[1]-n%ara[0];
		n += g2(a, ara[0], (i >> 31 & ara[0]) + i);
		a *= ara[0];
		ara += 2;
	}
	return n % a;	/* % out of the loop */
}

#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
	if (-(argc&0x1) & argc-1)
	{
		int a[129];

		a[--argc] = -1;
		argc--;
		do {
			a[argc] = atoi(argv[1+argc]);
		} while (argc--);
		printf("n = %I64u", h(a));
	} else
		printf("Usage: cr.exe (<ni> <mi>)+\nmi < ni != 1 and ni, nj coprime => n such that n%%ni = mi");
	return 0;
}
