#include "../src.hpp"
#include <cassert>
#include <sstream>

int main() {
    pylist a;
    a.append(1);
    pylist b = a;
    b.append(2);
    assert(a[1] == 2);
    pylist inner;
    inner.append(7);
    a[0] = inner;
    inner.append(9);
    assert(b[0][1] == 9);
    pylist c = a.pop();
    c = 50;
    assert(c == 50);
    a.append(inner);
    a[0] = 3;
    assert(inner[0] == 7);
    assert(2 * inner[1] + (inner[0] << 1 >> 1) -
           (1 ^ inner[1] ^ 1) - inner[0] / 1 - inner[0] % 8 + 1 == 3);
    assert(+inner[0] == 7 && -inner[0] == -7);
    assert((inner[0] & 3) == 3 && (inner[0] | 8) == 15);
    assert(inner[0] < inner[1] && inner[1] > 0);
    assert(inner[0] <= 7 && inner[0] >= 7 && inner[0] != 8);
    std::ostringstream out;
    out << a;
    assert(out.str() == "[3, [7, 9]]");
    a = a;
    a = a[1];
    assert(a[0] == 7);
    pylist parent;
    parent.append(pylist());
    parent[0].append(42);
    parent = parent[0];
    assert(parent[0] == 42);
    pylist integers;
    integers.append(10);
    pylist copied = integers[0];
    copied = 11;
    assert(integers[0] == 10);
    for (int i = 0; i < 1000000; ++i) integers.append(i);
    for (int i = 999999; i >= 0; --i) assert(integers.pop() == i);
    assert(integers.pop() == 10);
}
