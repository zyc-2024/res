#include <bits/stdc++.h>
using namespace std;
using u32 = uint32_t;
using u64 = uint64_t;
using u128 = unsigned __int128;
struct BigInt
{
    int sg;        // -1, 0, 1
    vector<u32> a; // 绝对值, 低位在前, 2^32 进制
    BigInt(long long v = 0)
    {
        sg = 0;
        a.clear();
        set_ll(v);
    }
    BigInt(const string &s) { *this = fromstr(s); }
    void set_ll(long long v)
    {
        a.clear();
        sg = 0;
        if (v == 0)
            return;
        unsigned long long u;
        if (v < 0)
        {
            sg = -1;
            u = (unsigned long long)(-(v + 1)) + 1;
        }
        else
        {
            sg = 1;
            u = (unsigned long long)v;
        }
        while (u)
        {
            a.push_back((u32)(u & 0xffffffffULL));
            u >>= 32;
        }
    }
    static void trimv(vector<u32> &v)
    {
        while (!v.empty() && v.back() == 0)
            v.pop_back();
    }
    static int cmp_mag(const vector<u32> &x, const vector<u32> &y)
    {
        if (x.size() != y.size())
            return x.size() < y.size() ? -1 : 1;
        for (size_t i = x.size(); i > 0; --i)
            if (x[i - 1] != y[i - 1])
                return x[i - 1] < y[i - 1] ? -1 : 1;
        return 0;
    }
    static vector<u32> add_mag(const vector<u32> &A, const vector<u32> &B)
    {
        vector<u32> r(max(A.size(), B.size()) + 1, 0);
        u64 carry = 0;
        for (size_t i = 0; i < r.size(); i++)
        {
            u64 cur = carry;
            if (i < A.size())
                cur += A[i];
            if (i < B.size())
                cur += B[i];
            r[i] = (u32)(cur & 0xffffffffULL);
            carry = cur >> 32;
        }
        trimv(r);
        return r;
    }
    static vector<u32> sub_mag(const vector<u32> &A, const vector<u32> &B)
    { // A >= B
        vector<u32> r(A.size(), 0);
        long long borrow = 0;
        for (size_t i = 0; i < A.size(); i++)
        {
            long long cur = (long long)A[i] - borrow - (i < B.size() ? (long long)B[i] : 0);
            if (cur < 0)
            {
                cur += (1LL << 32);
                borrow = 1;
            }
            else
                borrow = 0;
            r[i] = (u32)(cur & 0xffffffffLL);
        }
        trimv(r);
        return r;
    }
    static vector<u32> mul_mag(const vector<u32> &A, const vector<u32> &B)
    {
        vector<u32> r(A.size() + B.size() + 1, 0);
        for (size_t i = 0; i < A.size(); i++)
        {
            u64 carry = 0;
            for (size_t j = 0; j < B.size(); j++)
            {
                u128 cur = (u128)A[i] * B[j] + r[i + j] + carry;
                r[i + j] = (u32)(cur & 0xffffffffULL);
                carry = (u64)(cur >> 32);
            }
            size_t k = i + B.size();
            u64 cur = (u64)r[k] + carry;
            r[k] = (u32)(cur & 0xffffffffULL);
            u64 c2 = cur >> 32;
            size_t kk = k + 1;
            while (c2)
            {
                u64 cc = (u64)r[kk] + c2;
                r[kk] = (u32)(cc & 0xffffffffULL);
                c2 = cc >> 32;
                kk++;
            }
        }
        trimv(r);
        return r;
    }
    static vector<u32> shl_mag(const vector<u32> &A, unsigned long long k)
    {
        if (A.empty())
            return {};
        size_t ws = (size_t)(k / 32);
        unsigned bs = (unsigned)(k % 32);
        vector<u32> r(A.size() + ws + 1, 0);
        for (size_t i = 0; i < A.size(); i++)
        {
            u64 cur = (u64)A[i] << bs;
            r[i + ws] |= (u32)(cur & 0xffffffffULL);
            r[i + ws + 1] |= (u32)(cur >> 32);
        }
        trimv(r);
        return r;
    }
    static vector<u32> shr_mag(const vector<u32> &A, unsigned long long k)
    {
        size_t ws = (size_t)(k / 32);
        unsigned bs = (unsigned)(k % 32);
        if (ws >= A.size())
            return {};
        vector<u32> r(A.size() - ws, 0);
        for (size_t i = 0; i < r.size(); i++)
        {
            size_t idx = i + ws;
            u32 lo = A[idx] >> bs, hi = 0;
            if (bs && idx + 1 < A.size())
                hi = A[idx + 1] << (32 - bs);
            r[i] = lo | hi;
        }
        trimv(r);
        return r;
    }
    static long long bitlen(const vector<u32> &x)
    {
        if (x.empty())
            return 0;
        return (long long)(x.size() - 1) * 32 + (32 - __builtin_clz(x.back()));
    }
    static pair<vector<u32>, vector<u32>> divmod_mag(const vector<u32> &A, const vector<u32> &B)
    {
        vector<u32> q, rem;
        if (cmp_mag(A, B) < 0)
            return {q, A};
        long long nb = bitlen(A);
        for (long long i = nb - 1; i >= 0; --i)
        {
            rem = shl_mag(rem, 1);
            if ((A[(size_t)i / 32] >> (i % 32)) & 1u)
            {
                if (rem.empty())
                    rem.push_back(1);
                else
                    rem[0] |= 1u;
            }
            if (cmp_mag(rem, B) >= 0)
            {
                rem = sub_mag(rem, B);
                size_t w = (size_t)i / 32;
                if (q.size() <= w)
                    q.resize(w + 1, 0);
                q[w] |= (u32)(1u << (i % 32));
            }
        }
        trimv(q);
        trimv(rem);
        return {q, rem};
    }
    static vector<u32> to_twc(const BigInt &x, size_t words)
    {
        vector<u32> r(words, 0);
        if (x.sg >= 0)
        {
            for (size_t i = 0; i < x.a.size() && i < words; i++)
                r[i] = x.a[i];
        }
        else
        {
            vector<u32> m = x.a;
            size_t i = 0;
            while (i < m.size() && m[i] == 0)
            {
                m[i] = 0xffffffffu;
                i++;
            }
            m[i]--;
            for (size_t j = 0; j < m.size() && j < words; j++)
                r[j] = m[j];
            for (size_t j = 0; j < words; j++)
                r[j] = ~r[j];
        }
        return r;
    }
    static BigInt from_twc(const vector<u32> &r, size_t words)
    {
        BigInt x;
        bool neg = (r[words - 1] >> 31) & 1u;
        if (!neg)
        {
            x.a = r;
            trimv(x.a);
            x.sg = x.a.empty() ? 0 : 1;
        }
        else
        {
            vector<u32> m(words);
            for (size_t i = 0; i < words; i++)
                m[i] = ~r[i];
            u64 carry = 1;
            for (size_t i = 0; i < words && carry; i++)
            {
                u64 cur = (u64)m[i] + carry;
                m[i] = (u32)(cur & 0xffffffffULL);
                carry = cur >> 32;
            }
            trimv(m);
            x.a = m;
            x.sg = m.empty() ? 0 : -1;
        }
        return x;
    }
    static BigInt bitop(const BigInt &x, const BigInt &y, int op)
    {
        size_t words = max(x.a.size(), y.a.size()) + 2;
        vector<u32> A = to_twc(x, words), B = to_twc(y, words), R(words);
        for (size_t i = 0; i < words; i++)
        {
            if (op == 0)
                R[i] = A[i] & B[i];
            else if (op == 1)
                R[i] = A[i] | B[i];
            else
                R[i] = A[i] ^ B[i];
        }
        return from_twc(R, words);
    }
    static BigInt fromstr(const string &s)
    {
        BigInt r;
        r.a.clear();
        r.sg = 0;
        int i = 0;
        bool neg = false;
        if (i < (int)s.size() && (s[i] == '-' || s[i] == '+'))
        {
            neg = (s[i] == '-');
            i++;
        }
        for (; i < (int)s.size(); i++)
        {
            if (s[i] < '0' || s[i] > '9')
                continue;
            r.mul_small(10);
            r.add_small((u32)(s[i] - '0'));
        }
        if (neg && !r.a.empty())
            r.sg = -1;
        return r;
    }
    void mul_small(u32 m)
    {
        if (m == 0 || a.empty())
        {
            a.clear();
            sg = 0;
            return;
        }
        u64 carry = 0;
        for (size_t i = 0; i < a.size(); i++)
        {
            u64 cur = (u64)a[i] * m + carry;
            a[i] = (u32)(cur & 0xffffffffULL);
            carry = cur >> 32;
        }
        while (carry)
        {
            a.push_back((u32)(carry & 0xffffffffULL));
            carry >>= 32;
        }
    }
    void add_small(u32 v)
    {
        if (a.empty())
        {
            if (v == 0)
            {
                sg = 0;
                return;
            }
            a.push_back(v);
            sg = 1;
            return;
        }
        u64 carry = v;
        for (size_t i = 0; i < a.size() && carry; i++)
        {
            u64 cur = (u64)a[i] + carry;
            a[i] = (u32)(cur & 0xffffffffULL);
            carry = cur >> 32;
        }
        if (carry)
            a.push_back((u32)carry);
    }
    static u32 div_small(vector<u32> &m, u32 d)
    {
        u64 rem = 0;
        for (size_t i = m.size(); i > 0; --i)
        {
            u64 cur = (rem << 32) | m[i - 1];
            m[i - 1] = (u32)(cur / d);
            rem = cur % d;
        }
        trimv(m);
        return (u32)rem;
    }
    int sign() const { return sg; }
    friend int cmp(const BigInt &x, const BigInt &y)
    {
        if (x.sg != y.sg)
            return x.sg < y.sg ? -1 : 1;
        if (x.sg == 0)
            return 0;
        int c = cmp_mag(x.a, y.a);
        return x.sg > 0 ? c : -c;
    }
    friend bool operator<(const BigInt &x, const BigInt &y) { return cmp(x, y) < 0; }
    friend bool operator>(const BigInt &x, const BigInt &y) { return cmp(x, y) > 0; }
    friend bool operator<=(const BigInt &x, const BigInt &y) { return cmp(x, y) <= 0; }
    friend bool operator>=(const BigInt &x, const BigInt &y) { return cmp(x, y) >= 0; }
    friend bool operator==(const BigInt &x, const BigInt &y) { return cmp(x, y) == 0; }
    friend bool operator!=(const BigInt &x, const BigInt &y) { return cmp(x, y) != 0; }
    BigInt operator-() const
    {
        BigInt r = *this;
        r.sg = -r.sg;
        return r;
    }
    friend BigInt operator+(const BigInt &x, const BigInt &y)
    {
        if (x.sg == 0)
            return y;
        if (y.sg == 0)
            return x;
        BigInt r;
        if (x.sg == y.sg)
        {
            r.a = add_mag(x.a, y.a);
            r.sg = r.a.empty() ? 0 : x.sg;
        }
        else
        {
            int c = cmp_mag(x.a, y.a);
            if (c == 0)
                return BigInt(0);
            if (c > 0)
            {
                r.a = sub_mag(x.a, y.a);
                r.sg = x.sg;
            }
            else
            {
                r.a = sub_mag(y.a, x.a);
                r.sg = y.sg;
            }
        }
        return r;
    }
    friend BigInt operator-(const BigInt &x, const BigInt &y) { return x + (-y); }
    friend BigInt operator*(const BigInt &x, const BigInt &y)
    {
        if (x.sg == 0 || y.sg == 0)
            return BigInt(0);
        BigInt r;
        r.a = mul_mag(x.a, y.a);
        r.sg = x.sg * y.sg;
        return r;
    }
    friend BigInt operator/(const BigInt &x, const BigInt &y)
    {
        if (y.sg == 0)
            throw runtime_error("BigInt: divide by zero");
        BigInt q;
        auto pr = divmod_mag(x.a, y.a);
        q.a = pr.first;
        q.sg = q.a.empty() ? 0 : x.sg * y.sg;
        return q;
    }
    friend BigInt operator%(const BigInt &x, const BigInt &y)
    {
        if (y.sg == 0)
            throw runtime_error("BigInt: mod by zero");
        return x - (x / y) * y;
    }
    BigInt &operator+=(const BigInt &o) { return *this = *this + o; }
    BigInt &operator-=(const BigInt &o) { return *this = *this - o; }
    BigInt &operator*=(const BigInt &o) { return *this = *this * o; }
    BigInt &operator/=(const BigInt &o) { return *this = *this / o; }
    BigInt &operator%=(const BigInt &o) { return *this = *this % o; }
    BigInt operator<<(unsigned long long k) const
    {
        if (sg == 0)
            return *this;
        BigInt r = *this;
        r.a = shl_mag(r.a, k);
        return r;
    }
    BigInt operator>>(unsigned long long k) const
    { // 算术右移
        if (sg == 0)
            return *this;
        if (sg > 0)
        {
            BigInt r = *this;
            r.a = shr_mag(r.a, k);
            if (r.a.empty())
                r.sg = 0;
            return r;
        }
        vector<u32> m = a;
        size_t i = 0;
        while (i < m.size() && m[i] == 0)
        {
            m[i] = 0xffffffffu;
            i++;
        }
        m[i]--;
        vector<u32> c = shr_mag(m, k);
        u64 carry = 1;
        for (size_t j = 0; j < c.size() && carry; j++)
        {
            u64 cur = (u64)c[j] + carry;
            c[j] = (u32)(cur & 0xffffffffULL);
            carry = cur >> 32;
        }
        if (carry)
            c.push_back((u32)carry);
        BigInt r;
        r.a = c;
        r.sg = c.empty() ? 0 : -1;
        return r;
    }
    friend BigInt operator&(const BigInt &x, const BigInt &y) { return bitop(x, y, 0); }
    friend BigInt operator|(const BigInt &x, const BigInt &y) { return bitop(x, y, 1); }
    friend BigInt operator^(const BigInt &x, const BigInt &y) { return bitop(x, y, 2); }
    BigInt operator~() const { return -(*this + BigInt(1)); }
    static BigInt power(BigInt base, BigInt exp)
    {
        if (exp.sg < 0)
            throw runtime_error("BigInt: negative exponent");
        BigInt r(1);
        while (exp.sg > 0)
        {
            if (exp.a[0] & 1u)
                r = r * base;
            base = base * base;
            exp = exp >> 1;
        }
        return r;
    }
    friend ostream &operator<<(ostream &os, const BigInt &x)
    {
        if (x.sg == 0)
        {
            os << '0';
            return os;
        }
        if (x.sg < 0)
            os << '-';
        vector<u32> m = x.a;
        vector<u32> chunks;
        while (!m.empty())
            chunks.push_back(div_small(m, 1000000000u));
        os << chunks.back();
        for (int i = (int)chunks.size() - 2; i >= 0; i--)
            os << setw(9) << setfill('0') << chunks[i];
        return os;
    }
    friend istream &operator>>(istream &is, BigInt &x)
    {
        string s;
        is >> s;
        x = BigInt::fromstr(s);
        return is;
    }
};
int main()
{
    BigInt a, b;
    cin >> a >> b;
    cout << a + b << '\n'
         << a - b << '\n'
         << a * b << '\n';
    cout << a / b << '\n'
         << a % b << '\n';
    cout << (a < b) << (a == b) << (a != b) << '\n';
    cout << (a << 10) << ' ' << (a >> 10) << '\n';
    cout << (a & b) << ' ' << (a | b) << ' ' << (a ^ b) << ' ' << (~a) << '\n';
    cout << BigInt::power(a, b) << '\n';
    return 0;
}
