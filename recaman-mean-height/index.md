---
layout: default
title: "Mean-Height Coordinates, Divergence, and Collision Locality in Recamán's Sequence"
---

# Mean-Height Coordinates, Divergence, and Collision Locality in Recamán's Sequence

**Brandon Mikowski** — Independent researcher  
**September 4, 2026**  
**Updated December 7, 2026 (second revision)**  
**Preprint — not peer reviewed**

## Abstract

Recamán's sequence remains one of the best-known examples of a simple deterministic recurrence whose global behavior is poorly understood. In 2026 Benjamin Chaffin extended the computation beyond \(10^{612}\) terms, with 852655 still the smallest missing value. This preprint introduces a coordinate system based on the signed step height \(H_n\) and its running mean \(M_n\). It proves that both \(H_n\) and the Recamán values \(a_n\) tend to infinity; expresses the quotient and remainder in \(a_n=nq_n+r_n\) directly in terms of \(H_n\) and \(M_n\); identifies the classical remainder segments with integer crossings of \(M_n\); derives a collision-locality theorem; proves that every same-segment blocker at the critical quotient level \(q=2\) is an index-independent algebraic blocker; and proves that whenever the current least missing value is first attained, its height is never attained again. It further introduces a free-fall landing coordinate \(L_n=r_n-\binom{q_n+1}{2}\), proves its exact transition law, and derives interval-creation and blocker-renewal formulas for the alternating “ping-pong” regimes used in large computations. A two-hole theorem bounds the landing parameters for a hypothetical first hit, and an exact test at the last high of an alternating run includes all descending approaches. An explicit counterexample shows that a blocker three segments back does not guarantee protection. Coverage remains open.

**Keywords:** Recamán sequence; integer sequences; greedy recurrences; quotient-remainder dynamics; computational number theory.

## Scope, prior work, and verification status

The references below place this note within the existing study of Recamán's sequence, related recurrences, computational behavior, and height-type statistics. This paper does **not** claim to resolve the central coverage problem. Its contribution is a reformulation built from the running mean of the signed step height and the exact quotient-remainder coordinates that follow from it.

To the author's knowledge, after review of the sources cited here, the mean-height coordinate representation, the collision-locality theorem, the same-segment \(q=2\) universality theorem, the terminal-height theorem, and the free-fall/local-renewal formulation have not previously appeared in this form. This is a provisional novelty claim, not a claim of exhaustive literature priority; corrections and prior references are welcome.

**Proof status.** The formal statements in Sections 2–7 and 9 are presented as deductive results, except where a data-dependent step is explicitly identified. Their validity is intended to rest on those proofs, not on finite computation.

**Computational status.** Section 9 also reports gateway audits through 30 million terms. Section 8 reports an exact-integer audit of the first \(10^6\) terms. Appendix A audits the exit conditions for 852655 through \(10^{16}\) terms and gives explicit counterexamples to a general occupied-edge rule. These computations are used to check indexing and investigate finite patterns. It is not substituted for proof of any theorem.

**Open status.** Section 7 gives a conditional reduction and exact vacancy test for a hypothetical future hit of 852655. Those restrictions do not prove that 852655 occurs, that it is permanently missing, or that every nonnegative integer occurs.

No theorem in this preprint has yet been independently peer reviewed or formally verified in a proof assistant.

**December comparisons and revision.** Chardine [8] studies the same signed-step height (his balance \(\beta_n=H_n\)); his collision layer zero is the \(S=1\) case of Theorem 4.1. He uses a high-altitude walk game and a Lean-verified finite search to establish \(\limsup a_n/n^2\le1/14\). That is an upper growth bound, not a coverage or permanent-omission result. This revision relates his collision layers to the mature-hole gateway, incorporates the six-step low-landing recovery reported in [9], and distinguishes the deductive results from the finite audits. The December 7 revision adds Theorem 7.1, Propositions 7.2–7.3, and Appendix A.

## 1. Definition

Let \(a_0=0\). For \(n\ge1\),

\[
a_n=\begin{cases}
a_{n-1}-n,&\text{if }a_{n-1}-n\ge0\text{ and has not appeared before},\\
a_{n-1}+n,&\text{otherwise}.
\end{cases}
\]

Write

\[
a_n-a_{n-1}=n\varepsilon_n,\qquad \varepsilon_n\in\{-1,+1\},
\]

and define

\[
H_0=0,\qquad H_n=\sum_{k=1}^n\varepsilon_k,
\qquad
M_n=\frac1{n+1}\sum_{j=0}^nH_j.
\]

## 2. Height identity and divergence

### Proposition 2.1 — Height identity

For every \(n\ge1\),

\[
\boxed{a_n=nH_n-\sum_{j=0}^{n-1}H_j=n(H_n-M_{n-1}).}
\]

Consequently,

\[
\boxed{M_n-M_{n-1}=\frac{a_n}{n(n+1)}.}
\]

**Proof.** Since \(\varepsilon_k=H_k-H_{k-1}\), summation by parts gives

\[
a_n=\sum_{k=1}^n k\varepsilon_k
=\sum_{k=1}^n k(H_k-H_{k-1})
=nH_n-\sum_{j=0}^{n-1}H_j.
\]

The mean-increment formula follows immediately. ∎

For \(n\ge1\), \(a_n>0\): zero is already occupied, so it cannot be a legal subtraction endpoint, while additions are positive.

### Theorem 2.2 — Mean height and height diverge

\[
\boxed{M_n\to\infty\qquad\text{and}\qquad H_n\to\infty.}
\]

In particular, every fixed height occurs only finitely many times.

**Proof.** The preceding formula makes \(M_n\) strictly increasing. Suppose it were bounded, hence \(M_n\to L\). Since

\[
H_n-M_{n-1}=a_n/n>0,
\]

we have \(H_n>M_{n-1}\). If \(L\notin\mathbb Z\), eventually the integer \(H_n\ge\lceil L\rceil>L\), contradicting convergence of the Cesàro mean to \(L\). If \(L=h\in\mathbb Z\), eventually \(H_n\ge h\); because adjacent heights differ by exactly one, two consecutive heights cannot both equal \(h\). Thus every sufficiently late adjacent pair has average at least \(h+1/2\), again contradicting \(M_n\to h\). Therefore \(M_n\to\infty\), and \(H_n>M_{n-1}\) gives \(H_n\to\infty\). ∎

### Theorem 2.3 — Escape from bounded intervals

\[
\boxed{a_n\to\infty.}
\]

**Proof.** Fix \(B\). If \(n>B\) and \(a_n\le B\), step \(n\) cannot have been an addition because an addition gives \(a_n\ge n>B\). It was therefore a subtraction. Every legal subtraction endpoint is previously unseen, so all terms with \(n>B\) and \(a_n\le B\) are distinct members of the finite set \(\{0,1,\ldots,B\}\). Hence there are only finitely many. ∎

A useful corollary is that if \(a_n=x<n\), then \(x\) is appearing for the first time at index \(n\).

## 3. Mean-height quotient/remainder coordinates

Write the Euclidean division

\[
a_n=nq_n+r_n,\qquad q_n\ge0,\quad0\le r_n<n,
\]

and define

\[
c_n=\lceil M_{n-1}\rceil.
\]

### Theorem 3.1 — Exact coordinate representation

For every \(n\ge1\),

\[
\boxed{q_n=H_n-c_n,}
\]

\[
\boxed{r_n=n(c_n-M_{n-1}),}
\]

and

\[
\boxed{M_n=c_n+\frac{q_n-r_n}{n+1}.}
\]

If \(\delta_n=c_{n+1}-c_n\), then \(\delta_n\in\{0,1\}\) and

\[
\boxed{\delta_n=1\iff q_n>r_n.}
\]

Moreover,

\[
\boxed{q_{n+1}=q_n+\varepsilon_{n+1}-\delta_n,}
\]

\[
\boxed{r_{n+1}=r_n-q_n+(n+1)\delta_n.}
\]

**Proof.** Divide the height identity by \(n\): \(a_n/n=H_n-M_{n-1}\). Taking the integer and fractional parts gives the formulas for \(q_n\) and \(r_n\). Substituting into the definition of \(M_n\) yields the displayed formula for \(M_n\). Since \(a_n\le n(n+1)/2\), \(q_n\le(n+1)/2\), so \(M_n\) lies less than one integer above \(c_n\); hence \(c_n\) can only stay fixed or increase by one. The increase occurs exactly when \(M_n>c_n\), equivalently \(q_n>r_n\). The transition formulas follow directly. ∎

### Corollary 3.2 — Segment dynamics

On every maximal interval where \(c_n\) is constant,

\[
\boxed{q_{n+1}=q_n+\varepsilon_{n+1},\qquad r_{n+1}=r_n-q_n.}
\]

Thus \(q_n\) is a nonnegative nearest-neighbor walk and \(r_n\) is an exact discrete area counter. In particular, the remainder is nonincreasing inside a segment. The wraparounds observed computationally are exactly the integer crossings of the strictly increasing mean \(M_n\).

### Lemma 3.3 — Coarse segment-length bound

If \(s\) is the first index of a mean-height segment and \(N\) is in the same segment, then

\[
\boxed{N\le3s-1.}
\]

**Proof.** Within the segment,

\[
r_N=r_s-\sum_{k=s}^{N-1}q_k\ge0,
\]

while \(r_s<s\). The nonnegative nearest-neighbor walk \(q_k\) cannot have two consecutive zeros, hence

\[
\sum_{k=s}^{N-1}q_k\ge\left\lfloor\frac{N-s}{2}\right\rfloor.
\]

Therefore \(\lfloor(N-s)/2\rfloor<s\), giving the result. ∎

At a wrap, the next remainder also satisfies

\[
\boxed{r_{n+1}\ge\left\lceil\frac{n+1}{2}\right\rceil.}
\]

Indeed, when \(\delta_n=1\),

\[
r_{n+1}=r_n-q_n+n+1\ge n+1-q_n
\ge\left\lceil\frac{n+1}{2}\right\rceil,
\]

using \(r_n\ge0\) and \(q_n\le(n+1)/2\).

## 4. Collision locality

At state \(a_N\), suppose the proposed subtraction \(a_N-(N+1)\) is blocked because it equals an earlier term \(a_j\). Put \(L=N-j\) and \(S=H_N-H_j\).

### Theorem 4.1 — Collision identity and locality

The collision satisfies

\[
\boxed{N(S-1)=1+\sum_{t=0}^{L-1}t\,\varepsilon_{N-t}.}
\]

Consequently, either \(S=1\), or

\[
\boxed{\frac{L(L-1)}2+1\ge N.}
\]

Hence any blocker that is not an index-independent algebraic suffix identity has lag \(L=\Omega(\sqrt N)\).

**Proof.** The collision condition is \(a_N-a_j=N+1\). Reversing the \(L\) intervening steps gives

\[
\sum_{t=0}^{L-1}(N-t)\varepsilon_{N-t}=N+1,
\]

which is the first identity. If \(S\ne1\), then \(|S-1|\ge1\), while the absolute value of the weighted suffix is at most \(L(L-1)/2\), giving the bound. ∎

When \(S=1\), in chronological suffix coordinates \(\sigma_i=\varepsilon_{j+i}\), the collision is independent of the absolute index and is characterized by

\[
\sum_{i=1}^L\sigma_i=1,
\qquad
\sum_{i=1}^Li\sigma_i=L+1.
\]

Call such a sign word a **universal blocker**.

### Corollary 4.2 — Shortest universal blocker

The unique universal blocker of length three is

\[
\boxed{DUU.}
\]

**Proof.** Since \(\sum_i\sigma_i=1\) with each \(\sigma_i\in\{-1,+1\}\), the length \(L\) must be odd. Length one is impossible because the weighted condition would require \(\sigma_1=2\). At length three, the first condition forces exactly two up-steps and one down-step; the weighted condition \(\sum i\sigma_i=4\) places the down-step uniquely in the first position, giving \(DUU\). ∎

Therefore \(DUUD\) cannot occur in Recamán's sign word: after \(DUU\), the next proposed subtraction returns exactly to the value three steps earlier and is blocked.

### Corollary 4.3 — Congruence restriction on universal blocker lengths

Every universal blocker has length

\[
\boxed{L\equiv3\pmod4.}
\]

**Proof.** Let \(D\subseteq\{1,\ldots,L\}\) be the set of down-step positions. From \(\sum_i\sigma_i=1\), the length \(L\) is odd. Also,

\[
L+1
=\sum_{i=1}^L i\sigma_i
=\frac{L(L+1)}2-2\sum_{i\in D}i,
\]

so

\[
\sum_{i\in D}i
=\frac{(L+1)(L-2)}4.
\]

The left side is an integer. For odd \(L\), the right side is integral only when \(L\equiv3\pmod4\). ∎

Thus possible universal-blocker lengths are restricted to \(3,7,11,15,\ldots\). The congruence condition is necessary, not sufficient.

### Corollary 4.4 — Sharp lag bound for non-universal collisions

In the non-universal case \(S\ne1\) of Theorem 4.1, the collision lag \(L\) satisfies the stronger bound

\[
\boxed{
L\ge\left\lceil2\sqrt{N+2}-2\right\rceil.
}
\]

**Proof.** In chronological coordinates let

\[
p_k=\sum_{i=1}^k\sigma_i,
\qquad
p_0=0,
\qquad
p_L=S.
\]

Summation by parts in the collision equation gives the exact path-area identity

\[
\boxed{
\sum_{k=0}^{L-1}p_k=N(S-1)-1.
}
\]

For a \(\pm1\) path of length \(L\) from \(0\) to \(S\), the largest possible left-hand side is obtained by taking all upward steps first and all downward steps last. Writing \(U=(L+S)/2\), this maximum is

\[
A_{\max}(L,S)
=
\frac{L^2+2LS-S^2-2S}{4}.
\]

For fixed \(L\), the ratio

\[
\frac{A_{\max}(L,S)+1}{S-1}
\]

is decreasing for integers \(S\ge2\). Thus the weakest restriction in this branch occurs at \(S=2\), and

\[
N
\le
\frac{A_{\max}(L,2)+1}{1}
=
\frac{L^2+4L-4}{4}.
\]

If instead \(S\le0\), write \(T=-S\ge0\). Reflecting the path gives

\[
N(T+1)+1
=
-\sum_{k=0}^{L-1}p_k
\le
A_{\max}(L,T).
\]

For fixed \(L\), the ratio \((A_{\max}(L,T)-1)/(T+1)\) is decreasing for \(T\ge0\), so the weakest restriction occurs at \(T=0\), yielding

\[
N\le\frac{L^2-4}{4},
\]

or \(L\ge2\sqrt{N+1}\), which is stronger than the displayed bound. Thus all integer cases \(S\ne1\) are covered. ∎

This improves the coarse \(\sqrt{2N}\)-scale estimate of Theorem 4.1 to the asymptotically sharp path-area scale \(2\sqrt N\) under the fixed endpoint constraint.

## 5. Same-segment universality at the critical level q=2

At \(q_N=1\), the next subtraction candidate is simply

\[
a_N-(N+1)=r_N-1,
\]

so this is the level at which low holes are tested. At \(q_N=2\), the candidate is

\[
a_N-(N+1)=N+r_N-1,
\]

a high-value collision capable of interrupting an alternating descent.

### Theorem 5.1 — Same-segment q=2 blockers are universal

Let \(s\) be the first index of the current mean-height segment. Suppose \(N\) is in this segment, \(q_N=2\), and

\[
a_N-(N+1)=a_j
\]

for some \(s\le j<N\) in the same segment. Then

\[
\boxed{q_j=1\qquad\text{and}\qquad H_N-H_j=1.}
\]

Thus the intervening suffix is a universal blocker. Any genuinely non-universal blocker of a \(q=2\) subtraction must originate in an earlier mean-height segment.

**Proof.** Inside one segment,

\[
r_N=r_j-\sum_{k=j}^{N-1}q_k.
\]

Let \(Q=\sum_{k=j}^{N-1}q_k\). Since \(q_N=2\), the collision equation gives

\[
Q=N-1-jq_j.
\]

The case \(q_j=0\) is impossible because then \(a_j=r_j<j\), while the target is at least \(N-1\ge j\). If \(q_j\ge2\), nonnegativity and nearest-neighbor motion imply

\[
Q\ge\left\lfloor\frac{N-j}{2}\right\rfloor,
\]

which together with the preceding equation yields \(3j\le N-1\). But the segment-length bound gives \(N\le3s-1\), while \(j\ge s\), so \(3j\ge N+1\), a contradiction. Hence \(q_j=1\). Since \(c_j=c_N\), we get \(H_N-H_j=(c+2)-(c+1)=1\), and the collision-locality identity is the universal case. ∎

The theorem does not remove all global history. Exact computation gives genuine cross-segment blockers. In the million-term audit accompanying this preprint, the first non-universal cross-segment \(q=2\) blocker occurs at \(N=16279\), \(j=4159\):

\[
a_{16279}=34154,\qquad a_{4159}=17874,
\]

and \(34154-16280=17874\). Here \(H_{16279}=H_{4159}=17\), so the height change is zero.

## 6. Least missing values and terminal heights

Let \(V_n=\{a_0,\ldots,a_n\}\) and let \(\operatorname{mex}(V_n)\) denote the least nonnegative integer not in \(V_n\).

### Theorem 6.1 — Terminal-height theorem

Suppose

\[
m=\operatorname{mex}(V_{K-1}),\qquad a_K=m,
\]

and let \(h=H_K\). Then

\[
\boxed{H_n\ne h\quad\text{for every }n>K.}
\]

So the first hit of the current least missing value occurs at the final occurrence of its height.

**Proof.** Before index \(K\), all values \(0,\ldots,m-1\) have occurred, so \(K\ge m\). Thus step \(K+1\) is an addition and \(H_{K+1}=h+1\). Suppose \(T>K\) is the first return to height \(h\). Then \(H_j>h\) for \(K<j<T\). Let \(p_r=H_{K+r}-h\). Summation by parts over this positive excursion gives

\[
a_T-a_K=-\sum_{r=1}^{T-K-1}p_r<0.
\]

Hence \(a_T<m\). The return step is a subtraction, but every nonnegative integer below \(m\) had already appeared before \(K\); a negative destination is also forbidden. Contradiction. ∎

It follows that every value whose first-occurrence index sets a new record is attained at a terminal height. Together with \(H_n\to\infty\), this also proves abstractly that every fixed height has a final occurrence.

## 7. The unresolved value 852655

Benjamin Chaffin's 2026 computation extends beyond \(10^{612}\) terms with

\[
\boxed{852655}
\]

still the smallest missing value. His published low-hole list begins

\[
852655,\quad930058,\quad930557,\quad964420,\ldots
\]

so every integer from 852656 through 930057 had appeared by that cutoff.

Assume hypothetically that \(a_K=852655\) for some \(K>10^{612}\). Since \(K>852655\),

\[
(q_K,r_K)=(0,852655).
\]

The terminal-height theorem implies that, until the next mean crossing, the quotient can never return to zero. In fact the first three steps after a hypothetical hit are forced. Writing only the quotient-remainder state,

\[
\boxed{
(0,m)\longrightarrow(1,m)\longrightarrow(2,m-1)\longrightarrow(3,m-3),
}
\]

where \(m=852655\). The first addition is forced because subtraction from \(m\) at index \(K+1\) would be negative. The second is forced because the next subtraction candidate is \(m-1\), already occupied. The third is forced because the proposed subtraction from the \(q=2\) state returns to \(a_{K-1}\); equivalently, the local sign suffix is the universal blocker \(DUU\).

Starting from \(q=3\), any positive nearest-neighbor quotient path that avoids zero has, over \(s\) further source states, total quotient at least

\[
\left\lfloor\frac{3s}{2}\right\rfloor+2,
\]

attained by the slow descent \(3,2,1,2,1,2,\ldots\). If \(s=568434\) transitions occurred without a mean crossing, the remainder would therefore have fallen by at least

\[
\left\lfloor\frac{3(568434)}2\right\rfloor+2=852653,
\]

which is larger than the available remainder \(m-3=852652\). Hence the next mean-height segment must begin no later than

\[
\boxed{K+568437.}
\]

So a future hit would occur in a substantially narrower terminal window than the coarse one-step remainder bound gives.

There is also a corridor extending **77,403 units above the hole**. If \(q=1\) and

\[
852657\le r\le930058,
\]

then the attempted subtraction target \(r-1\) lies in the already occupied interval \([852656,930057]\), so the walk is reflected upward. The exceptional state

\[
\boxed{(q,r)=(1,852656)}
\]

would subtract directly to 852655.

If a trajectory inside this corridor is eventually to reach \((0,852655)\) without a mean crossing, even a monotone descent from quotient \(q\) consumes at least the triangular area \(q(q+1)/2\). Therefore

\[
\frac{q(q+1)}2\le930058-852655=77403,
\]

and hence

\[
\boxed{q\le392.}
\]

Thus the final low corridor is finite-width in both coordinates. The same-segment \(q=2\) obstruction is algebraically classified by Theorem 5.1; the unresolved mechanism is the family of genuinely cross-segment blockers.

These restrictions **do not prove** that 852655 occurs or that it is permanently missing.

### Theorem 7.1 — A two-hole bound on the terminal approach

Write \(U\) for addition and \(D\) for subtraction. Let \(0<g<h\) with \(h\equiv g\pmod 3\), and put \(M=(h-g)/3-1\). Suppose \(a_K=g\) is a first occurrence, \(h\) has not occurred through \(K\), the first occurrence of \(g+1\) is strictly before \(K-2\), and \(K>h+2M+9\). Then, for some \(0\le m\le M\), the state at \(t=K-2m-3\) has
\[
q_t=3,\qquad L_t=P=g+3m,\qquad a_t=3t+P+6,
\]
and the move word from \(t\) to \(K\) is \(DD(UD)^mD\). No occupancy assumption on the whole interval \((g,h)\) is needed.

**Proof.** Strip the maximal suffix of complete \(UD\) pairs immediately before the final subtraction. If it contains \(m\) pairs, it starts at \(s=K-1-2m\). Each \(UD\) pair lowers the value by one and advances the index by two. The successive subtraction offers from its low states are \(P,P-3,\ldots,g\), where \(P=g+3m\) and \(a_s=s+P+1\). If \(m>M\), one of the earlier offers would be \(h\). At that point the sequence would have to subtract, since \(h\) is positive and unvisited, contrary to the specified \(U\) move. Thus \(m\le M\).

If the step into \(s\) were \(U\), then at \(J=s-1\) the value would be \(x=P+1<J\). A term below its own index must have been obtained by subtraction, and thus is a first occurrence. When \(m=0\), this contradicts the assumed earlier occurrence of \(g+1\) because \(x=g+1\) and \(J=K-2\). When \(m\ge1\), the two additions immediately after \(J\) and the following proposed subtraction would land at \(x+J=a_{J-1}\); that subtraction is illegal. Hence the step into \(s\) was \(D\). The preceding step was also \(D\), since a preceding \(U\) would extend the stripped suffix by one pair. Reversing these two subtractions yields \(a_t=3t+P+6\) at \(t=s-2\). The index bound ensures \(t>P+6\), so the quotient and landing coordinate are as stated. ∎

### Proposition 7.2 — The last high of an alternating run and its exact vacancy test

In Theorem 7.1, trace the consecutive \(D\) moves immediately preceding \(t\) back to the state \(b\) just after the preceding \(U\). Set \(Q=3+t-b\). Then \(b\) is the last high of a maximal run of complete \(UD\) pairs, and
\[
a_b=Qb+P+\binom{Q+1}{2},\qquad
D^{Q-1}(UD)^mD,\qquad K=b+Q+2m,
\]
where the middle expression gives the move word from \(b\) to \(K\). Here \(Q\) is the coefficient determined by the descending word; it is the ordinary quotient at \(b\) when \(P+\binom{Q+1}{2}<b\).

Conversely, suppose \(Q\ge3\), \(m\ge0\), \(P=g+3m\), and the displayed formula for \(a_b\) holds at an index \(b\ge1\). Suppose \(g\) is unvisited and \(g+3,g+6,\ldots,P\) have all occurred by \(b\). Put \(A=b+Q+P\). The indicated word follows and first hits \(g\) if and only if every value in the following set is unvisited through \(b\):
\[
\left\{(Q-j)(b+j)+P+\binom{Q-j+1}{2}:1\le j\le Q-2\right\}
\ \cup\ \bigl([A-m,A]\cap\mathbb Z\bigr).
\]

**Proof.** Subtracting \(n+1\) from \(qn+P+\binom{q+1}{2}\) gives \((q-1)(n+1)+P+\binom q2\). Reversing this identity along the consecutive subtractions establishes the formula at \(b\). The move into \(b\) is \(U\) and the next two moves are \(DD\), so the \(UD\) pair at \(b\) is the last in that alternating run. The staircase in the test consists of the first \(Q-2\) subtraction targets, all strictly above \(A\); the next subtraction reaches \(A\). The marked offers \(P,P-3,\ldots,g+3\) then force the \(m\) additions, whose upper values all exceed \(A\). The intervening subtractions require exactly \(A-1,\ldots,A-m\), and the last offer is \(g\). This proves sufficiency; necessity follows because each required subtraction must visit a new value. ∎

For \(g=852655\) and \(h=930058\), \(M=25800\), giving 25,801 possible values of \(P\), not a bound on the number of future candidate times. Once the intervening corridor is occupied, the vacancy test applies to every sufficiently late candidate while \(h\) remains missing. It includes descending approaches from above quotient 3. Appendix A gives finite checks and examples, including why inspecting only quotient-3 alternating exits is insufficient.

### Proposition 7.3 — Sufficient depth of an older occupied interval

Let \(a_j=E\) at quotient \(1\), let the next move be \(U\), and consider a later quotient-\(2\) state \(N\) in the same mean-height segment before any return to quotient \(1\). Put \(p=E-j-1\) and \(B=a_N-N-1\), the subtraction offer. Fix a nonnegative remainder floor \(R\) and require \(r_N\ge R\). If \(p<R\), there is no such state. Otherwise
\[
B\ \ge\ j+R+\left\lceil 2\sqrt{p-R+4}-4\right\rceil.
\]
Thus an already occupied interval ending at \(E-1\) that reaches this lower bound blocks every such offer. For the second gate of Proposition 7.2 in the target band one may use \(R=g+3\).

**Proof.** Put \(D=N-j-1\) and \(S=\sum_{j<i<N}(q_i-1)\). The remainder evolution gives \(p=D+S+r_N\) and \(B-j=D+r_N\). The quotient at \(j+1\) and at \(N\) is \(2\); between these states, \(q_i-1\) is bounded above by one plus the smaller of the distances from the two endpoints. Hence \(S\le D+\lfloor D^2/4\rfloor\). In particular \(p\ge r_N\), and
\[
B-j-R \ge D+\max\bigl(0,p-R-2D-D^2/4\bigr).
\]
The right side, relaxed to real \(D\ge0\), decreases up to the positive-root threshold \(2\sqrt{p-R+4}-4\) and increases thereafter (when \(p=R\), the threshold is zero). Taking the ceiling yields the bound. Also \(B=E-1-S\le E-1\), so the stated interval covers the offer. ∎

An anchor for this test can arise without a search for individual blocker values. If a block of \(UD\) pairs ends at a quotient-\(1\) low value \(E=a_j\) and continues \(UU\), the second \(U\) rejects \(E-1\), which neither the completed pairs nor the first \(U\) could have written. The successive low values of the block were fresh. Consequently \(E-1\) was the right endpoint of an occupied component at block entrance. The proposition specifies sufficient depth for that component; it does not guarantee the depth. Appendix A exhibits a component three segments old that does not reach far enough.

## 8. Computational audit

The theorems in Sections 2–6 do not use this computation as a premise. An exact-integer implementation was used only to stress-test indexing, verify that the coordinate formulas agree with the generated recurrence on a large finite range, and investigate conjectural strengthenings. An exhaustive audit through the first \(10^6\) terms found:

| Audit item | Result |
|---|---:|
| Coordinate/transition identity violations | 0 |
| Occurrences of forbidden DUUD | 0 |
| Same-segment blocked q=2 events | 87,469 |
| Same-segment q=2 events failing universality | 0 |
| Cross-segment blocked q=2 events with height change 1 | 7,604 |
| Cross-segment blocked q=2 events with height change 0 | 129 |
| First non-universal cross-segment q=2 event | N=16279, j=4159 |

The audit is a finite reproducibility and implementation check, not evidence substituted for proof. In particular, a zero count in a finite audit does not establish a universal statement; universal claims above rely on their deductive arguments.

## 9. Free-fall landing coordinate and local renewal

The quotient-remainder coordinates admit a second quantity that is useful for studying low-value landings. Define

\[
\boxed{
L_n=r_n-\binom{q_n+1}{2}.
}
\]

If, starting from \(a_n=nq_n+r_n\), the next \(q_n\) steps were all subtractions, then their total size would be

\[
(n+1)+(n+2)+\cdots+(n+q_n)
=q_n n+\binom{q_n+1}{2},
\]

so the resulting value would be exactly \(L_n\). For this reason call \(L_n\) the **free-fall landing coordinate**.

### Theorem 9.1 — Exact transition law for the free-fall coordinate

If there is no mean-height crossing at step \(n\), then

\[
\boxed{
L_{n+1}=
\begin{cases}
L_n,&\varepsilon_{n+1}=-1,\\
L_n-(2q_n+1),&\varepsilon_{n+1}=+1.
\end{cases}}
\]

Thus within a mean-height segment, \(L_n\) is nonincreasing: legal subtractions leave it unchanged and additions decrease it by an explicit odd amount.

At a mean-height crossing \((\delta_n=1)\), the exact jump is

\[
\boxed{
L_{n+1}=
\begin{cases}
L_n+n+q_n,&\varepsilon_{n+1}=-1,\\
L_n+n+1-q_n,&\varepsilon_{n+1}=+1.
\end{cases}}
\]

**Proof.** Substitute the transition formulas of Theorem 3.1 into
\(L_{n+1}=r_{n+1}-\binom{q_{n+1}+1}{2}\). If \(\delta_n=0\), then a subtraction has \(q_{n+1}=q_n-1\) and \(r_{n+1}=r_n-q_n\), while an addition has \(q_{n+1}=q_n+1\) and the same remainder update. The two displayed formulas follow by cancellation of consecutive triangular numbers. If \(\delta_n=1\), use
\(r_{n+1}=r_n-q_n+n+1\) and
\(q_{n+1}=q_n+\varepsilon_{n+1}-1\), giving the two crossing formulas. ∎

For a fixed target \(g\), put \(\lambda_n=L_n-g\). At a \(q=0\) state, \(a_n=L_n\); at a \(q=1\) state, the proposed subtraction endpoint is also \(L_n\). In particular, once \(L_n<g\) inside a mean-height segment, no later term in that segment can equal \(g\), because any later occurrence of the fixed value \(g<n\) would require \(q=0\), while \(L\) cannot increase before the next mean crossing.

### Theorem 9.2 — Ping-pong interval creation and blocker-spine renewal

Fix one mean-height segment. Suppose that at index \(n_0\),

\[
q_{n_0}=p,\qquad a_{n_0}=A,
\]

and that the next \(2t\) steps form \(t\) complete alternating cycles

\[
UDUD\cdots UD,
\]

so the quotient alternates \(p,p+1,p,p+1,\ldots,p\) without a mean crossing. Then for \(0\le k\le t\),

\[
\boxed{a_{n_0+2k}=A-k,}
\]

and for \(0\le k<t\),

\[
\boxed{a_{n_0+2k+1}=A+n_0+k+1.}
\]

Hence the block visits the two contiguous intervals

\[
\boxed{[A-t,A]}
\qquad\text{and}\qquad
\boxed{[A+n_0+1,A+n_0+t]}.
\]

Moreover, the proposed subtraction endpoints at the lower \(q=p\) states are

\[
\boxed{
B_k=A-n_0-1-3k
\qquad(0\le k<t),
}
\]

so the blocker probes move with universal stride \(-3\), independently of \(p\). Because each of the first \(t\) lower steps is an addition, every \(B_k\) in this range is already occupied (or, if negative, subtraction is forbidden).

At the next lower state, let

\[
B_t=A-n_0-1-3t.
\]

If \(B_t\ge0\) is unoccupied, the next step is a legal subtraction and lands exactly on \(B_t\), extending the stride-three blocker spine by one newly visited point.

If instead \(B_t\) is occupied, the next step is an addition. If the following downward candidate \(A-t-1\) is also occupied, a second addition is forced; provided no mean crossing intervenes, the next subtraction candidate is then exactly \(A+n_0+t\), the top of the upper interval already created by the block, so a third addition is forced. Thus the alternative exit carries the quotient upward by three levels.

**Proof.** One \(UD\) cycle starting from index \(n\) and value \(x\) gives

\[
x\xrightarrow{U}x+n+1
\xrightarrow{D}x-1.
\]

Iteration yields the two value formulas. At lower state \(n_0+2k\), subtraction would land at

\[
(A-k)-(n_0+2k+1)
=A-n_0-1-3k,
\]

giving the blocker spine. The two exit claims follow by applying the recurrence to the next candidate. In the carry-up case, after the first two additions the next downward candidate simplifies to \(A+n_0+t\), which was visited at the last upper state of the completed ping-pong block. ∎

### Corollary 9.3 — Exact landing-potential loss in a ping-pong block

Under the hypotheses of Theorem 9.2,

\[
\boxed{L_{n_0+2t}=L_{n_0}-t(2p+1).}
\]

Consequently, for any fixed interval \(G=[g,g+w]\), if

\[
L_{n_0}-t(2p+1)<g,
\]

then after the completed block no later term in the same mean-height segment can enter \(G\).

**Proof.** Each cycle contains one addition from quotient \(p\), which lowers \(L\) by \(2p+1\), and one subtraction, which leaves \(L\) unchanged. The clearance statement follows from Theorem 9.1. ∎

Theorems 9.1–9.2 give an exact local mechanism by which long alternating runs both consume landing potential and manufacture new occupied intervals and blocker spines.

### Theorem 9.4 — Fixed-height transport potential

For any fixed integer \(h\), define

\[
x_n^{(h)}=H_n-h
\]

and

\[
\boxed{
\Phi_h(n)
=
a_n-nx_n^{(h)}
-\frac{x_n^{(h)}(x_n^{(h)}+1)}2.
}
\]

Then this potential is valid across the entire sequence, without resetting at a mean-height crossing, and obeys

\[
\boxed{
\Phi_h(n+1)=
\begin{cases}
\Phi_h(n),&\varepsilon_{n+1}=-1,\\
\Phi_h(n)-\bigl(2x_n^{(h)}+1\bigr),&\varepsilon_{n+1}=+1.
\end{cases}}
\]

For adjacent baselines,

\[
\boxed{
\Phi_{h+1}(n)=\Phi_h(n)+n+x_n^{(h)}.
}
\]

When \(c_n=h\), one has \(x_n^{(h)}=q_n\) and

\[
\boxed{\Phi_h(n)=L_n.}
\]

Thus the large jump in \(L_n\) at a mean-height crossing is not a discontinuity of the underlying fixed-height dynamics; it is the exact change of coordinates obtained by replacing baseline \(h\) with \(h+1\).

**Proof.** Put \(x=x_n^{(h)}\). Since

\[
a_{n+1}=a_n+(n+1)\varepsilon_{n+1},
\qquad
x_{n+1}^{(h)}=x+\varepsilon_{n+1},
\]

the quantity \(a_{n+1}-(n+1)x_{n+1}^{(h)}\) equals
\(a_n-(n+1)x\), independently of the sign. If the step is down, the triangular correction changes from \(x(x+1)/2\) to \(x(x-1)/2\), exactly cancelling the additional \(-x\). If the step is up, the same calculation leaves the decrement \(2x+1\). The baseline-shift identity follows by replacing \(x\) with \(x-1\). Finally, when \(c_n=h\), \(x=H_n-c_n=q_n\) and \(a_n-nq_n=r_n\), so \(\Phi_h(n)=r_n-q_n(q_n+1)/2=L_n\). ∎

### Theorem 9.5 — One-shot threshold reduction inside a mean-height segment

Fix a target integer \(g\ge0\) and a mean-height segment on which \(c_n=h\). Assume the indices under consideration exceed \(g\). Because \(L_n\) is nonincreasing inside the segment, there is at most one first index \(t\) at which

\[
L_t\le g.
\]

Before that index, the segment cannot contain \(g\). If

\[
L_t<g,
\]

then the remainder of the segment cannot contain \(g\) either.

If instead

\[
L_t=g
\]

and \(q_t=Q\), then exactly one of the following occurs:

1. the next \(Q\) steps are all legal subtractions, in which case
   \[
   a_{t+Q}=g;
   \]
2. one of those proposed subtractions is blocked, forcing an addition; that addition lowers \(L\) strictly below \(g\), after which \(g\) is impossible for the remainder of the segment.

Thus one entire mean-height segment has at most one genuine opportunity to hit a fixed late target \(g\), and that opportunity is a finite downward staircase.

**Proof.** For \(n>g\), an occurrence \(a_n=g\) must have \(q_n=0\), hence \(a_n=L_n\). Therefore no state with \(L_n>g\) can equal \(g\), and Theorem 9.1 shows that once \(L_n<g\), it cannot return to \(g\) before the segment ends.

Now suppose \(L_t=g\). A subtraction preserves \(L\), while an addition from quotient \(q\) lowers it by \(2q+1>0\). Hence as long as \(L\) remains equal to \(g\), every step must be a subtraction and \(q\) falls by one each time. Also, while \(L=g\),

\[
r=g+\frac{q(q+1)}2\ge q,
\]

so the mean-crossing condition \(q>r\) cannot occur. Therefore \(Q\) uninterrupted subtractions reach \(q=0\) and value \(g\). Any earlier blocked subtraction forces an addition and hence moves \(L\) below \(g\), permanently clearing the target for that segment. ∎

### Theorem 9.6 — Exact dangerous staircase and finite entrance certificate

Under the dangerous case of Theorem 9.5, suppose \(L_t=g\) and \(q_t=Q\). If the free fall succeeds, write

\[
K=t+Q.
\]

Then the complete terminal staircase is

\[
\boxed{
a_{K-j}
=
jK+g-\binom j2
\qquad(0\le j\le Q).
}
\]

In particular, every value with \(0\le j<Q\) must be previously unvisited at the moment it is reached.

Define, at the entrance time \(t\), the moving history profile

\[
\boxed{
P_\ell(t)
=
\{a_i-\ell t-g:0\le i\le t\}.
}
\]

For \(2\le j\le Q\), define the fixed certificate coordinate

\[
\boxed{
\gamma_{Q,j}
=
\frac{(j-1)(2Q-j+2)}2.
}
\]

Then, assuming \(g\) itself is still unvisited at time \(t\),

\[
\boxed{
\text{the staircase hits }g
\iff
\gamma_{Q,j}\notin P_{j-1}(t)
\text{ for every }2\le j\le Q.
}
\]

Equivalently, occupation of **any one** of these finitely many coordinates certifies protection at that entrance.

The profile has the exact global update law

\[
\boxed{
P_\ell(n+1)
=
\bigl(P_\ell(n)-\ell\bigr)
\cup
\{a_{n+1}-\ell(n+1)-g\}.
}
\]

Therefore every previously occupied interval in level \(\ell\) drifts rigidly left by \(\ell\) per time step, while newly visited values are inserted explicitly. This transport law is valid through mean-height crossings.

**Proof.** If \(q=j\), \(L=g\), and the eventual hit occurs at \(K\), then the state lies at index \(K-j\), with

\[
r=g+\frac{j(j+1)}2.
\]

Hence

\[
a_{K-j}
=
(K-j)j+g+\frac{j(j+1)}2
=
jK+g-\binom j2.
\]

At the state with quotient \(j\), the proposed subtraction endpoint is the next staircase value with quotient \(j-1\). Transporting an old occupied value from entrance time \(t=K-Q\) forward by \(Q-j\) steps at profile level \(j-1\) shifts its coordinate by \(-(j-1)(Q-j)\). The coordinate that would block the descent is therefore

\[
\frac{(j-1)(j+2)}2+(j-1)(Q-j)
=
\frac{(j-1)(2Q-j+2)}2
=
\gamma_{Q,j}.
\]

The staircase values are strictly ordered because

\[
a_{K-j}-a_{K-(j-1)}=K-j+1>0,
\]

so values newly inserted earlier in the same descent cannot equal a later subtraction target. Thus the listed entrance coordinates are necessary and sufficient for an old-history collision before the final step to \(g\). The profile update formula is immediate from its definition: every old value is re-centered from \(\ell n\) to \(\ell(n+1)\), and the new term is then inserted. ∎

### Corollary 9.7 — Triangular certificate ladder

Let

\[
T_s=\frac{s(s+1)}2.
\]

The entrance certificate coordinates of Theorem 9.6 satisfy

\[
\boxed{
\gamma_{Q,j}=T_Q-T_{Q-j+1}.
}
\]

Equivalently, writing \(s=Q-j+1\), the required certificate at profile level \(Q-s\) is the triangular deficit

\[
\boxed{
T_Q-T_s,
\qquad 1\le s\le Q-1.
}
\]

Thus the full protection test at an exact threshold is a finite **triangular ladder** of history sites below the common anchor \(T_Q\).

The ladder is exactly self-similar under a legal subtraction:

\[
\boxed{
\gamma_{Q,j}-(j-1)=\gamma_{Q-1,j}.
}
\]

Hence, after one legal downward step from quotient \(Q\) to quotient \(Q-1\), the remaining certificate problem is literally the same ladder problem with \(Q\) replaced by \(Q-1\).

**Proof.** Substituting \(s=Q-j+1\) into the formula of Theorem 9.6 gives

\[
T_Q-T_s
=
\frac{Q(Q+1)-(Q-j+1)(Q-j+2)}2
=
\frac{(j-1)(2Q-j+2)}2.
\]

The transport identity follows immediately:

\[
\gamma_{Q,j}-(j-1)
=
\frac{(j-1)(2Q-j)}2
=
\gamma_{Q-1,j}.
\]

∎

### Corollary 9.8 — The local threshold deficit

Suppose an exact threshold \((Q,L=g)\) is created by an addition from quotient \(Q-1\) during a \((Q-1)/Q\) ping-pong block, and suppose that addition is forced by an occupied subtraction candidate.

Immediately before the threshold addition,

\[
L-g=2Q-1.
\]

Writing \(d=r-g\), this gives

\[
d=T_{Q-1}+2Q-1.
\]

After the addition, the fresh interval manufactured at profile level \(Q-1\) begins at

\[
\boxed{
T_Q=\gamma_{Q,Q}+1.
}
\]

Meanwhile the occupied blocker that forced the threshold addition appears at profile level \(Q-2\) at the same coordinate

\[
\boxed{
T_Q=\gamma_{Q,Q-1}+3
}
\]

when \(Q\ge3\).

Therefore the ping-pong block that creates the exact threshold does **not** automatically certify safety. Its newly created structures sit immediately above the first required ladder sites: one unit above the top certificate and one stride-three step above the next certificate. Any protection at the threshold must therefore come from older history, from an interval that extends the fresh structure downward, or from a deeper ladder level.

**Proof.** At the lower \(q=Q-1\) state before the threshold addition,

\[
L-g=d-T_{Q-1}=2Q-1,
\]

hence \(d=T_{Q-1}+2Q-1\). The lower interval in \(P_{Q-1}\) produced by the completed ping-pong cycles has lower endpoint \(d\) at that time. Advancing one step to the threshold shifts level \(Q-1\) left by \(Q-1\), so its lower endpoint becomes

\[
d-(Q-1)
=
T_{Q-1}+Q
=
T_Q.
\]

Since \(\gamma_{Q,Q}=T_Q-T_1=T_Q-1\), the first identity follows.

The subtraction candidate that forces the threshold addition has coordinate \(d-1\) in level \(Q-2\) before the addition. After the one-step shift it has coordinate

\[
d-1-(Q-2)
=
T_Q.
\]

Since \(\gamma_{Q,Q-1}=T_Q-T_2=T_Q-3\), the second identity follows. ∎

### Theorem 9.9 — The \(q=2\) gateway for a previously flanked hole

Fix \(g\), and let \(J\) be the **first-occurrence index** of \(g+1\). Suppose \(g\) remains missing. For any prospective first-hit index \(K>\max\{J+2,g+5\}\), a hit of \(g\) is equivalent to the existence, at \(n=K-2\), of a state with

\[
\boxed{q_n=2,\qquad L_n=g}
\]

whose next subtraction is legal.

Indeed, every such unblocked gateway hits \(g\) exactly two steps later.

**Proof.** First suppose \(q_n=2\), \(L_n=g\), and the subtraction at step \(n+1\) is legal. Then \(r_n=g+3\), so

\[
a_n=2n+g+3.
\]

After subtraction,

\[
a_{n+1}=n+g+2=(n+1)+(g+1),
\]

hence \(q_{n+1}=1\), \(r_{n+1}=g+1\), and \(L_{n+1}=g\). Since \(g\) is still missing, the next subtraction is legal and gives \(a_{n+2}=g\).

Conversely, suppose \(a_K=g\) is a first hit with \(K>\max\{J+2,g+5\}\). Since \(K>g\), the hit is by subtraction, so

\[
a_{K-1}=K+g=(K-1)+(g+1),
\]

and therefore \(q_{K-1}=1\), \(L_{K-1}=g\). The step into this state cannot have been an addition: that would force \(a_{K-2}=g+1\), but any term less than its index can only arise as a legal subtraction endpoint and hence must be new, contradicting the occurrence of \(g+1\) at index \(J<K-2\). Thus step \(K-1\) was a subtraction. Reversing it gives

\[
a_{K-2}=2K+g-1=2(K-2)+(g+3),
\]

so \(q_{K-2}=2\), \(r_{K-2}=g+3\), and \(L_{K-2}=g\). That subtraction was legal, giving the required unblocked gateway. ∎

**Boundary exception (two-step neighbor completion).** If \(a_J=g+1\) at any index \(J\ge g\) while \(g\) is missing, the next step is forced upward: its proposed subtraction target is \(g-J\le0\) (zero is already occupied). The following proposed subtraction lands exactly on \(g\), so \(a_{J+2}=g\). For example, \(a_{129}=5\), \(a_{130}=135\), \(a_{131}=4\); the late hit of \(4\) is **not** preceded by a \(q=2\) gateway. This is why Theorem 9.9 requires \(J<K-2\), not merely that \(g+1\) occurred before the hit.

For \(g=852655\), \(852656\) first occurs at index \(246755\), long before Chaffin's \(10^{612}\)-term horizon. Thus every hypothetical post-cutoff hit of 852655 must pass through the \(q=2\) gate described above.

### Theorem 9.10 — How old a \(q=2\) gateway blocker must be

Assume \(g\) is missing at a \(q=2\), \(L=g\) gateway at index \(N\). Suppose the proposed subtraction is blocked by an earlier term \(a_j\), and put \(\ell=N-j\). For the same-segment conclusion below, assume additionally that all values in

\[
[g+1,g+W]
\]

had already been visited before index \(j\), not merely before \(N\).

If \(j\) lies in the same mean-height segment as \(N\), then the blocker is universal by Theorem 5.1, and

\[
\boxed{\ell\ge W.}
\]

Together with Corollary 4.3, this means \(\ell\ge W\) and \(\ell\equiv3\pmod4\); the least integer satisfying both is a lower bound, not a required equality.

If \(j\) lies in an earlier mean-height segment, then either

\[
\boxed{
\frac{\ell(\ell-1)}2+1\ge N,
}
\]

or

\[
\boxed{
\ell\ge\frac{N-g-2}{2}.
}
\]

**Proof.** At the gateway,

\[
a_N=2N+g+3,
\]

so the blocked subtraction target is

\[
a_j=N+g+2.
\]

In the same-segment case, Theorem 5.1 gives \(q_j=1\). Hence

\[
r_j=a_j-j=g+\ell+2
\]

and therefore

\[
L_j=r_j-1=g+\ell+1.
\]

The universal blocker runs from quotient one at \(j\) to quotient two at \(N\). Let \(\sigma_1,\ldots,\sigma_\ell\) be its sign word and let

\[
q_k=1+\sum_{i=1}^k\sigma_i
\qquad(0\le k\le\ell).
\]

The universal-blocker identities imply

\[
\sum_{k=1}^{\ell-1}q_k=\ell-2.
\]

Since the quotient is nonnegative inside one segment, some internal \(q_k\) must equal zero; otherwise the sum would be at least \(\ell-1\). At that internal \(q=0\) state, the actual Recamán value equals its landing coordinate. The landing coordinate is nonincreasing from \(g+\ell+1\) to \(g\), and it cannot equal \(g\) because \(g\) is still missing. Thus this internal \(q=0\) state visits some integer in

\[
[g+1,g+\ell+1].
\]

Such a late \(q=0\) value must be a first occurrence. If \(\ell<W\), the entire displayed interval is contained in the already occupied corridor \([g+1,g+W]\), a contradiction. Hence \(\ell\ge W\). Corollary 4.3 supplies the congruence restriction.

Now suppose the blocker is cross-segment and put \(S=H_N-H_j\). If \(S\ne1\), Corollary 4.4 gives the stronger bound \(\ell\ge\lceil2\sqrt{N+2}-2\rceil\), which in particular implies the first displayed lower bound. If \(S=1\), then because \(j\) is in an earlier segment, \(c_j<c_N\). Since \(q_N=2\),

\[
1=S=(c_N+2)-(c_j+q_j),
\]

so \(q_j=c_N-c_j+1\ge2\). Therefore

\[
N+g+2=a_j\ge2j=2(N-\ell),
\]

which rearranges to the second lower bound. ∎

**Why the earlier cutoff is necessary.** At \(N=35\), \(a_{35}=78\) gives a gateway for \(g=5\), and \(a_{24}=42\) blocks its next subtraction. The two indices have the same segment parameter \(c_{24}=c_{35}=5\), and the lag is \(11\). All of \([6,18]\) had occurred by the gateway, but \(17,16,15,14\) first appeared inside the suffix, at indices \(25,27,29,31\), respectively. Taking \(W=13\) therefore refutes the earlier wording with occupation required only before the gateway.

For the known corridor above 852655,

\[
W=930057-852655=77402.
\]

Hence a same-segment blocker of a future \(q=2\) gateway whose witness index follows the occupation of the entire corridor has lag at least

\[
\boxed{77403}.
\]

The following count strengthens this substantially when the whole blocker lies after a computation horizon whose remaining holes are known.

### Theorem 9.11 — A same-segment universal blocker forces many new landings

Suppose a same-segment \(q=2\) gateway blocker has lag

\[
\ell=4m-1.
\]

Then its sign word contains at least \(m\) internal up-steps whose source quotient is \(q=0\). The corresponding \(q=0\) states are distinct first occurrences, and their values all lie in

\[
\boxed{(g,\,g+4m].}
\]

**Proof.** By Corollary 4.3, \(\ell=4m-1\). A universal blocker has sign sum one, hence it contains

\[
U=\frac{\ell+1}{2}=2m
\]

up-steps. At the earlier blocker state, Theorem 5.1 gives \(q=1\), and from Theorem 9.10 the landing coordinate is

\[
L_{\rm start}=g+\ell+1=g+4m.
\]

At the gateway, \(L_{\rm end}=g\). Inside one mean-height segment, only up-steps change \(L\), and an up-step from source quotient \(q\) lowers it by \(2q+1\). Therefore

\[
4m
=
\sum_{U\text{-steps}}(2q+1)
=
2\sum_{U\text{-steps}}q+2m,
\]

so

\[
\boxed{\sum_{U\text{-steps}}q=m.}
\]

Let \(z\) be the number of these \(2m\) up-steps whose source quotient is zero. Every other source quotient is at least one, so

\[
m
=
\sum q
\ge
2m-z,
\]

and therefore

\[
\boxed{z\ge m.}
\]

At a \(q=0\) state one has \(a=L<n\), so the value is necessarily appearing for the first time. The landing coordinate is nonincreasing from \(g+4m\) to \(g\), while \(g\) itself is still missing, hence all these distinct first occurrences lie in \((g,g+4m]\). ∎

### Corollary 9.12 — Hole-density obstruction after Chaffin's horizon

Let \(H\) denote the horizon of Chaffin's computation beyond \(10^{612}\), and suppose a same-segment gateway blocker begins after \(H\). If its lag is \(4m-1\), then at least \(m\) of the values still missing at horizon \(H\) must lie in

\[
(g,g+4m].
\]

For \(g=852655\), an exhaustive check of Chaffin's published list of all holes below \(2^{32}\) finds **no** positive integer \(m\) with

\[
g+4m<2^{32}
\]

for which the interval \((g,g+4m]\) contains at least \(m\) published holes. The published file expands to 1,277,400 missing integers below \(2^{32}\), including \(g\) itself. Even after \(g+4m\) passes \(2^{32}\), make the maximally generous assumption that **every** integer at or above \(2^{32}\) is still missing. Then the total number of available first-occurrence slots in \((g,g+4m]\) is at most

\[
1,277,399+\max\bigl(0,\,g+4m-2^{32}+1\bigr).
\]

Theorem 9.11 requires this quantity to be at least \(m\). Together with the exhaustive check below \(2^{32}\), this forces

\[
\boxed{m\ge1,430,945,747}
\]

and therefore

\[
\boxed{\ell=4m-1\ge5,723,782,987.}
\]

The data step is finite rather than deductive; a short verifier is included at [verify_hole_density.py](verify_hole_density.py). It downloads Chaffin's published hole file, expands the ranges, checks the interval-density condition below \(2^{32}\), and verifies the conservative capacity bound above it.

A genuinely cross-segment blocker remains the main unresolved alternative. The next theorem sharpens its shorter-lag branch.

### Theorem 9.13 — Fixed-height lower bound for a cross-segment gateway blocker

Let a \(q=2,L=g\) gateway at index \(N\) be blocked by \(a_j=N+g+2\) from an earlier mean-height segment, and put \(\ell=N-j\). If

\[
\ell<\frac{N-g-2}{2},
\]

then \(q_j=1\). Put

\[
d=c_N-c_j\ge1.
\]

Then

\[
\boxed{
\ell
\ge
\sqrt{4Nd+2d^2+6d}-d-1.
}
\]

In particular,

\[
\boxed{
\ell\ge\sqrt{4N+8}-2.
}
\]

**Proof.** If \(q_j\ge2\), then

\[
N+g+2=a_j\ge2j=2(N-\ell),
\]

which is exactly the excluded half-index inequality. Hence \(q_j=1\).

Use the fixed-height potential of Theorem 9.4 with baseline \(h=c_j\). At \(j\), its height coordinate is \(x_j=1\), and

\[
\Phi_h(j)
=
a_j-j-T_1
=
g+\ell+1.
\]

At the gateway, \(x_N=d+2\), so

\[
\Phi_h(N)
=
2N+g+3-N(d+2)-T_{d+2}
=
g+3-Nd-T_{d+2}.
\]

Thus the required potential drop is

\[
D
=
Nd+\ell-2+T_{d+2}.
\]

The fixed-height coordinate changes by \(\pm1\) at every step. Since it rises from \(1\) to \(d+2\) in \(\ell\) steps, the number of up-steps is

\[
U=\frac{\ell+d+1}{2}.
\]

The \(k\)-th up-step can start at height at most \(k\): before it there have been only \(k-1\) earlier up-steps. Therefore Theorem 9.4 gives the upper bound

\[
D
\le
\sum_{k=1}^{U}(2k+1)
=
U(U+2).
\]

Substitution and simplification yield

\[
(\ell+d+1)^2
\ge
4Nd+2d^2+6d,
\]

which proves the first bound.

For fixed \(N\), the right-hand expression after solving for \(\ell\),

\[
f(d)=\sqrt{4Nd+2d^2+6d}-d-1,
\]

is increasing for \(d>0\), because

\[
(2N+2d+3)^2-(4Nd+2d^2+6d)>0.
\]

Hence its minimum for integer \(d\ge1\) occurs at \(d=1\), giving \(\ell\ge\sqrt{4N+8}-2\). ∎

For every prospective gateway far beyond Chaffin's \(10^{612}\) horizon, the half-index alternative of Theorem 9.10 is much larger than this bound. Thus every cross-segment blocker there must reach back at least approximately

\[
\boxed{2\times10^{306}}
\]

indices.

### Proposition 9.14 — Sharpness of quarter-density for symbolic blockers

The quarter-density lower bound of Theorem 9.11 cannot be improved using only the universal-blocker equations, nonnegative quotient paths, and the forbidden-word restriction \(DUUD\).

For every integer \(k\ge0\), consider the sign word

\[
\boxed{W_k=(UD)^k\,D\,(UD)^k\,UU.}
\]

Its length is \(\ell=4k+3\). Starting from \(q_0=1\), the quotient path is nonnegative and ends at \(q_\ell=2\). Among its internal states, exactly \(k+1=(\ell+1)/4\) have \(q=0\). Also,

\[
\sum_{i=1}^{\ell}\sigma_i=1,\qquad
\sum_{i=1}^{\ell}i\sigma_i=\ell+1.
\]

Consequently \(W_k\) is a universal-blocker word, and it contains no occurrence of \(DUUD\).

**Proof.** The first \((UD)^k\) oscillates between quotients \(1\) and \(2\). The central \(D\) reaches quotient \(0\); the second \((UD)^k\) oscillates between \(0\) and \(1\), returning to \(0\) after each \(UD\) pair. The final \(UU\) ends at quotient \(2\). There are \(k+1\) internal zero-quotient states, \(k\) quotient-two states, and \(2k+1\) quotient-one states, so

\[
\sum_{i=1}^{\ell-1}q_i
=2k+(2k+1)=4k+1=\ell-2.
\]

Together with \(q_\ell-q_0=1\), this is equivalent to the two universal-blocker identities. Finally, every consecutive \(UU\) occurs at the end of the word, so \(DUUD\) does not occur. ∎

This is a **symbolic sharpness** result, not a claim that every \(W_k\) occurs in the actual Recamán sequence. Any stronger exclusion of long blockers must use additional properties of the visited history.

### Theorem 9.15 — Landing shadows and future gateway protection windows

At any index \(j\ge1\) with \(q_j=0\), write \(a_j=x\). Since \(0\le x<j\), the next subtraction candidate is negative, so the following addition is forced:

\[
\boxed{a_{j+1}=j+x+1.}
\]

Define the **landing shadow**

\[
\boxed{S_j=j+a_j\qquad(q_j=0).}
\]

For a later \(q=2,L=g\) gateway at index \(N>j+1\), the subtraction target is \(N+g+2\). Therefore the earlier landing guarantees that this gateway is blocked whenever

\[
\boxed{S_j=N+g+1.}
\]

More generally, suppose \(q_{j_0}=0\), \(a_{j_0}=A\), and the next \(2t\) steps form \(t\) complete \(UD\) cycles between quotients zero and one. The landing shadows at indices \(j_0+2k\), \(0\le k<t\), are consecutive:

\[
\boxed{S_{j_0+2k}=j_0+A+k.}
\]

Consequently the block automatically protects every *later* \(q=2,L=g\) gateway whose index lies in the \(t\)-integer interval

\[
\boxed{
j_0+A-g-1
\ \le N\le\
j_0+A+t-g-2,
}
\]

provided the gateway occurs after the block has completed.

**Proof.** At a \(q=0\) state \(a_j=x<j\), so the proposed subtraction \(x-(j+1)\) is negative and the next value equals \(j+x+1=S_j+1\). A \(q=2,L=g\) gateway at \(N\) proposes \(N+g+2\); equality with the earlier upper value is exactly \(S_j=N+g+1\), hence forces an addition.

During a complete \(UD\) cycle from the lower state, the lower value decreases by one and the index increases by two. Thus \(a_{j_0+2k}=A-k\), giving \(S_{j_0+2k}=j_0+A+k\). The associated forced additions visit all integers in \([j_0+A+1,j_0+A+t]\). Rewriting \(N+g+2\) as an element of that interval gives the displayed gateway-time window. ∎

This theorem supplies a concrete sufficient **history-dependent** certificate; it does not assert that all gateways lie inside these windows. Proving such coverage for a specified mature hole—or incorporating the other sources of old blockers—is a possible route to the global renewal theorem.

### Proposition 9.16 — Six-step recovery of the landing phase

Suppose a subtraction at index \(T\) first attains \(g\), with \(T>g>9\), and \(g-1\) was already visited before \(T\). Put
\[
X=g+2T+2,\qquad Y=g+T-3.
\]
The subtraction proposed at step \(T+6\) is \(g-9\) if and only if both \(X\) and \(Y\) were unvisited before \(T\). The sequence takes that subtraction if and only if \(g-9\) was also unvisited before \(T\).

**Proof.** The first three steps after \(T\) are additions: their proposed targets are \(g-(T+1)<0\), \(g-1\), and \(g+T=a_{T-1}\). Thus \(a_{T+3}=g+3T+6\). If the next two moves are subtractions, their targets are \(X\) and \(Y\), and the subsequent offer is \(g-9\). All three targets are distinct from the values actually taken from \(T\) up to the respective offers. In particular, \(T>g\) ensures the three forced additions are above \(g-9\), \(Y>g\), and \(X\) and \(Y\) are distinct from those additions. The first two subtractions therefore occur exactly when \(X\) and \(Y\) were unvisited before \(T\). If either move is an addition, the value at \(T+5\) is strictly larger than on the two-subtraction path, so the next offer cannot equal \(g-9\). ∎

**Relation to the landing coordinate.** At \(T+3\), the quotient is \(3\) and the remainder is \(g-3\), so the free-fall coordinate is \(L_{T+3}=g-9\). When the two high targets are open, both subtractions preserve this landing coordinate and the path re-offers \(g-9\) at time \(T+6\), on the same stride-three phase: \(2(g-9)+3(T+6)=2g+3T\). Re-offering a value and visiting it for the first time are different events. The six-step recovery was reported by u/ojju and the Spiral project on December 6, 2026 [9]; this proposition gives a direct recurrence proof and expresses it in the present coordinates.

### Proposition 9.17 — Exact path-area deficit for short cross-segment blockers

Use the hypotheses of Theorem 9.13 and let \(d=c_N-c_j\). For the suffix from \(j\) to \(N\), let \(I\) be the number of ordered pairs in which a down-step comes before an up-step. Then
\[
\boxed{8I=(\ell+d+1)^2-4Nd-2d^2-6d.}
\]
In particular, if also \(\ell<\sqrt{8N+20}-3\), then \(d=1\) by Theorem 9.13, and \(\ell=2h\) is even. This case requires
\[
\boxed{2I=(h+1)^2-N-2,\qquad h\equiv N+1\pmod 2.}
\]

**Proof.** The short-lag hypothesis gives \(q_j=1\), so the height difference is \(S=H_N-H_j=d+1\). Write \(p_k=H_{j+k}-H_j\). Summation by parts in Theorem 4.1 gives \(A:=\sum_{k=0}^{\ell-1}p_k=Nd-1\). The word with all up-steps before all down-steps has maximum area
\[
A_{\max}=\frac{\ell^2+2\ell S-S^2-2S}{4}.
\]
An adjacent \(DU\) replaced by \(UD\) increases the area by two. Sorting the word requires exactly \(I\) such swaps, so \(A=A_{\max}-2I\). Substituting \(S=d+1\) proves the formula; with \(d=1\), parity gives the stated congruence. ∎

**A constraint on near-minimum witnesses.** Fix \(B\ge0\). If \(d=1\) and \(\ell\le 2\sqrt N+B\), the identity gives \(I=O_B(h)\). Every down-step in the first \(\lfloor h/2\rfloor\) positions precedes at least \(h+1-\lfloor h/2\rfloor\) up-steps. Hence that initial portion contains only \(O_B(1)\) down-steps and therefore contains a consecutive run of \(\Omega_B(\sqrt N)\) up-steps. For such a run starting at \(m\ge1\), the third and each subsequent proposed target equals \(a_{m+t-2}-1\) at step \(m+t\), \(t\ge3\). This lies strictly between two consecutive values of the rising run, and is positive. Each such target must therefore have been visited before the run began. The exact deficit identity is a necessary test on symbolic words, not a proof that any particular short blocker is realizable. The collision layer \(H_N-H_j-1\) in Chardine's terminology [8] equals \(d\) for this short gateway branch.

### Computational supplement — Recovery offers and landing shadows

An exact-integer audit through \(3{,}000{,}000\) steps found 1,011 low first hits satisfying the hypotheses of Proposition 9.16 for which the six-step outcome lay within the audit. Of those, 115 re-offered \(g-9\), and six took it. The two-target condition agreed with the actual offer in all 1,011 cases.

For a separate audit of Theorem 9.15, count all \(q=2,L=g\) states where \(g\ge0\) is still missing and \(g+1\) has already appeared. A blocked gateway has a landing shadow if its subtraction target was previously visited by an addition from a quotient-zero state. The two index ranges gave:

| Gateway index range | Candidate gateways | Blocked | With a landing shadow |
|---|---:|---:|---:|
| 1 to 3,000,000 | 522 | 272 | 246 |
| 3,000,001 to 30,000,000 | 1,054 | 565 | 520 |

The two audits use all eligible values, not just 852655. They do not establish that the recovery phase persists indefinitely or that all future gateways are covered. The source is [verify_gateway_audits.cpp](verify_gateway_audits.cpp).

### Consequence for the renewal problem

The global obstruction can now be stated in two equivalent ways.

At an arbitrary exact threshold \((Q,L=g)\), protection is a finite triangular-ladder certificate. For a mature hole \(g\) still missing beyond the boundary and index conditions of Theorem 9.9, any future first hit must pass through its \(q=2\) gateway. Thus permanent omission of such a hole is equivalent to the absence of any later unblocked \(q=2,L=g\) gateway.

For 852655, Corollary 9.12 constrains the lag of a same-segment blocker beginning after the known horizon; it does not exclude a witness from before that horizon. Cross-segment blockers obey the lag bounds of Theorems 9.10 and 9.13, with the exact short-lag filter in Proposition 9.17. This still does not prove the gateway is always blocked—or that an exact gateway ever occurs—but it excludes one class of *possible blockers* if the gateway occurs. Importantly, excluding blockers makes a gateway **more dangerous**, not less: to prove omission one must show that the gateway never occurs or that some blocker necessarily exists.

## 10. Open problems

1. **Global renewal across mean crossings.** Extend Theorem 9.2 from one mean-height segment to an entrance-to-entrance invariant: prove, or disprove, that the intervals and stride-three blocker spines manufactured by one dangerous excursion necessarily regenerate a sufficient blocking configuration before the next one. For the target pair, one specific question is whether every eligible alternating exit in Proposition 7.2 has an occupied rung or an occupied point of its required interval. Appendix A shows that an older interval can run out even when it is anchored three segments back. A renewal argument would need to guarantee enough interval depth, not merely its age.
2. **Effective escape.** Theorem 2.3 proves that for each fixed \(B\), there is a finite last index \(F(B)\) for which \(a_n\le B\). An explicit bound with \(F(852655)<10^{612}\) would combine with Chaffin's computation to prove that 852655 never appears.
3. **Cross-segment collision classification.** Classify the non-universal blockers at \(q=2\), especially the observed height-change-zero family.
4. **Terminal-height values.** Study \(a_{\tau_h}\), where \(\tau_h\) is the final occurrence of height \(h\).
5. **Coverage.** Determine whether every nonnegative integer occurs.

## Appendix A. Finite exit audit and edge counterexamples

**Target and cutoff.** With \(g=852655\) and \(h=930058\), the open corridor \((g,h)\) first became fully occupied at index \(3\,883\,017\,802\,360\), on the first visit to 852850. Through sequence index \(10^{16}\), neither endpoint appeared. The post-fill census counted the following candidates at quotient 3 with \(L_t\in\{g,g+3,\ldots,h-3\}\), allowing two steps of lookahead within the scan:

| Type of state | Candidates | First failed subtraction |
|---|---:|---|
| Low state reached by subtraction from quotient 4, across six alternating blocks | 22,115 | First |
| High state reached by addition, across two alternating blocks | 10,320 | Second |
| One state reached by addition outside the audited alternating blocks | 1 | First |
| Total | 32,436 | None passed both |

Each of the six low-branch episodes is covered by one earlier upper-branch interval in the same mean-height segment. The two second-gate episodes contain 5,160 candidates each but give only **two** distinct older intervals: the first was written on a lower branch and the second on an upper branch. Both sources were three mean-height segments back. The gap recurred in these two episodes, but the counterexample below shows that age alone does not guarantee protection.

**How the scan was checked.** An interval implementation skips complete \(UD\) blocks with exact integer arithmetic. A second enumerator detects a possible \(DD\) at its intermediate state: if the incoming move was \(D\), the corresponding quotient-3 parameter at the preceding state is \(P=a_n-2n-3\). The second \(D\) of \(DD\) is never a batched \(D\), because a batched \(D\) immediately follows \(U\). The second enumerator gives zero post-fill double subtractions in the target band and agrees with a term-by-term run on all 11 in-band double subtractions through three million terms. A literal audit also checked the descent formula and vacancy conditions on 250 mature first-hit controls, with effective orders 3, 4, and 5. The long scan agrees with 69 published [Chaffin landing checkpoints](https://benchaffin.com/recaman/rec-landings-1e612.txt). It audits entrance conditions; it is not a new occurrence record.

**A general occupied-edge rule fails.** In a separate scan through 100 million terms, 28 controls met the following strict conditions: both same-residue endpoints were still absent at block entrance, the intervening corridor was already filled, one older lower-branch interval covered all tested blocked probes through its lower edge, and the next probe three below that edge was unvisited while the high state was still in the quotient-3 band. The sequence went on to hit the smaller endpoint. For example, take \(g=647172\) and \(h=669114\). The older interval was \([18727222,18730906]\); its last covered probe was \(18727222\), and \(18727219\) was open. At \(t=18078100\), the high state still had \(L_t=649116=g+3\cdot648\). The first hit of \(g\) was at \(18079399\). In this restricted sample, 22 source intervals were from the same segment and six were one segment back; the sample does not prove protection for any larger gap.

A second control comes from the target corridor itself. At index \(3883017801294\), the quotient-4 state with \(L=854443\) is the final high in a quotient-3/4 alternating run. Its descent enters the quotient-3 state at the next index and ultimately hits 852850 at \(3883017802360\), while 930058 is still absent. This illustrates why the higher-order entrances in Proposition 7.2 cannot be omitted.

### A three-segment escape with an anchored old interval

The gap of three observed in the two target episodes is **not sufficient for protection**. In the standard sequence, an upper branch in segment 54, from an alternating block beginning at \(25498970977839\), wrote the entire interval
\[
[102481036126390,\ 102481038722755].
\]
In segment 57, an earlier quotient-\(1/2\) run ended at \(j=102481001840060\) with low value \(E=102481038722756\), then continued \(UU\). The old interval ends at \(E-1\), the historical anchor from Proposition 7.3.

A later quotient-\(2/3\) block in segment 57 contained 634,171 complete \(UD\) pairs. All its low offers, from \(102481038028902\) down to \(102481036126392\) in steps of three, were blocked by that one older interval. The next offer \(B=102481036126389\) was open, one below the old lower endpoint and three below the preceding offer. At its final high \(t=102481003385944\), the state had \(q_t=3\) and \(P=L_t=32740442\). All of the cited old witnesses have height 58, one below the quotient-\(2\) state following \(t\); these are universal blockers in the sense of Theorem 4.1.

Take \(g=32631887\) and \(h=34483856\). Both were missing at block entrance, \(g+1\) had appeared, and every required residue-lane entry \(g+3,g+6,\ldots,P\) was occupied. Both initial subtractions and the required low interval were open; the sequence first hit \(g\) at \(102481003458317\), with \(h\) still missing. This case meets the residue-lane hypotheses of the exact vacancy test, not the stronger condition that every intervening integer of every residue is already occupied. The age, the anchor, and the continuous protection before this exit did not prevent the hit. This does not establish any occurrence of 852655.

See the [three-segment replay instructions](audit-dec-2026/gap3-reproduction.txt), [replay source](audit-dec-2026/break_dynamic_h.cpp), and [recorded output](audit-dec-2026/gap3-anchored-escape.txt).

**Reproduction.** See the [audit instructions](audit-dec-2026/README.txt), [endpoint audit source](audit-dec-2026/exit_audit.cpp), [full candidate census source](audit-dec-2026/inheritance_census.cpp), and [edge-control results](audit-dec-2026/edge_summary.txt).

## References

1. N. J. A. Sloane, *My Favorite Integer Sequences*, in *Sequences and Their Applications (SETA '98)*, Springer, 1999, 103–130.
2. E. W. Weisstein, *Recamán's Sequence*, MathWorld. <https://mathworld.wolfram.com/RecamansSequence.html>
3. M. A. Alekseyev, J. S. Myers, R. Schroeppel, S. R. Shannon, N. J. A. Sloane, P. Zimmermann, *Three Cousins of Recamán's Sequence*, Fibonacci Quarterly 60(3) (2022), 201–219. <https://arxiv.org/abs/2004.14000>
4. D. G. Korssjoen, B. Li, S. Steinerberger, R. Tripathi, R. Zhang, *Finding Structure in Sequences of Real Numbers via Graph Theory: a Problem List*, Involve 15 (2022), 251–270. <https://arxiv.org/abs/2012.04625>
5. B. Chaffin, *The Recamán Sequence*, computational project page, 2026. <https://benchaffin.com/recaman/recaman.html>
6. B. Chaffin, *Holes less than 2^32 after 10^612 terms*, data file, 2026. <https://benchaffin.com/recaman/rec-holes-2_32.txt>
7. OEIS A005132, A064228, A064289, A064293, A064294, A064492, A065051, A065052, A393814, A393815. <https://oeis.org/A005132>
8. C. Chardine, *Recamán’s sequence at high altitude*, December 2026. <https://arxiv.org/abs/2612.03291>
9. u/ojju (Spiral project), *Exploring why Recamán’s sequence returns to missed numbers*, December 6, 2026. [Public research note](https://www.reddit.com/r/visualizedmath/comments/1ye434f/exploring_why_recamans_sequence_returns_to_missed/).

## Disclosure

An OpenAI language model was used extensively during exploration, derivation attempts, algebraic checking, code generation, computational auditing, and drafting. Provisional claims were repeatedly checked against the recurrence and re-derived before inclusion where possible. The author takes responsibility for the claims and any errors in this manuscript. This document remains a preprint: it has not undergone independent peer review, and its theorems have not yet been formally verified in a proof assistant.