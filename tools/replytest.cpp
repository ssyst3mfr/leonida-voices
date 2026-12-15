// Offline regression tests. No account or running game required.
#include "../src/llm.h"
#include <cassert>
#include <cstdio>

int main() {
    using namespace lv;
    auto complete = parseReplyJson(R"({"say":"Salut !","act":"follow","mood":"happy","trust":2})");
    assert(complete.ok && complete.acts.size() == 1 && complete.trust == 2);
    for (auto text : {R"({"say":"Ça va ?","act":"follow","trust":4,)",
                      R"({"say":"Ça va ?","act":"follow",})",
                      R"({"say":"Ça va ?","act":"follow","note":"abc)",
                      R"({"say":"Ça va ?")"}) {
        auto r = parseReplyJson(text);
        assert(r.ok && r.say == "Ça va ?" && r.act == "none" && r.acts.empty());
        assert(!r.trust && r.note.empty() && parseReplyJson(r.raw).ok);
    }
    assert(!parseReplyJson(R"({"say":"incomplet)").ok);
    assert(!parseReplyJson("no data").ok);
    assert(parseReplyJson(R"({"act":"follow"})").ok);
    puts("Reply tests OK");
}
