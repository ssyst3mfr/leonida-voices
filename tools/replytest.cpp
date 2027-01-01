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
    // "bio" trop longue, coupee par la limite de tokens : les actions d'avant sont completes
    for (const char* text : {R"({"say":"Ok","act":"follow+dance","trust":1, "bio":"Marco, 21 ans, dans)", R"({"say":"Ok","act":"follow+dance","trust":1,"bio":"Marco \u00)",
                             R"({"say":"Ok","act":"follow+dance","trust":1,"bio":)"}) {
        auto r = parseReplyJson(text);
        assert(r.ok && r.say == "Ok" && r.act == "follow+dance" && r.trust == 1);
    }
    assert(parseReplyJson(R"({"say":"Ok","act":"follow","bio":"Marco, 21 a)").bio == "Marco, 21 a");
    assert(!parseReplyJson(R"({"say":"incomplet)").ok);
    assert(!parseReplyJson("no data").ok);
    assert(parseReplyJson(R"({"act":"follow"})").ok);
    // le texte colle au nom de l'action, avec ou sans deux-points
    const auto acts = [](const char* act) { Reply r; r.act = act, r.n = 50; splitActs(r); return r.acts; };
    auto a = acts("photo+post_photo: Big boss en ville");
    assert(a.size() == 2 && a[1].name == "post_photo" && a[1].place == "Big boss en ville");
    a = acts("tag_wall vice");
    assert(a.size() == 1 && a[0].name == "tag_wall" && a[0].place == "vice");
    a = acts("blackjack n=100");
    assert(a.size() == 1 && a[0].name == "blackjack" && a[0].n == 100);
    a = acts("hire(guard)+follow");
    assert(a.size() == 2 && a[0].place == "guard" && a[0].n == 50 && a[1].name == "follow");
    a = acts("give_ride_to1+fistfight");
    assert(a.size() == 2 && a[0].name == "give_ride_to" && a[1].name == "fistfight");
    puts("Reply tests OK");
}
