#include "ui_component_tests.h"

#include "ui/ui_component.h"
#include "ui/ui_dialogue.h"

#include <memory>

void UIComponentTests::record(const std::string& name, bool passed,
                              const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int UIComponentTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int UIComponentTests::getFailCount() const {
    return static_cast<int>(results.size()) - getPassCount();
}

std::string UIComponentTests::getSummary() const {
    return "UIComponentTests: Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool UIComponentTests::runAllTests() {
    results.clear();

    // Visibility is the same flag render() and onEvent() read, so a toggle has
    // to be visible to both.
    {
        UIComponent component("visibility");
        component.initialize();
        const bool initiallyVisible = component.isVisible();
        component.setVisible(false);
        const bool hidden = !component.isVisible();
        component.setVisible(true);
        const bool shown = component.isVisible();
        record("setVisible toggles isVisible",
               initiallyVisible && hidden && shown,
               std::string("initial=") + (initiallyVisible ? "true" : "false") +
                   " hidden=" + (hidden ? "true" : "false") +
                   " shown=" + (shown ? "true" : "false"));
    }

    // removeChild must drop the child's back-pointer; a stale weak_ptr would
    // keep getAbsolutePosition() adding a parent that is no longer there.
    {
        auto parent = std::make_shared<UIComponent>("parent");
        auto child = std::make_shared<UIComponent>("child");
        parent->initialize();
        child->initialize();
        parent->addChild(child);
        const bool linked = child->getParent() == parent;
        parent->removeChild(child);
        const bool unlinked = child->getParent() == nullptr;
        record("removeChild clears the parent link",
               linked && unlinked,
               std::string("linked=") + (linked ? "true" : "false") +
                   " unlinked=" + (unlinked ? "true" : "false"));
    }

    // The rect test is what the renderer's DOWN path consults.
    {
        UIComponent component("rect");
        component.initialize();
        component.setPosition(10.0f, 20.0f);
        component.setSize(100.0f, 50.0f);
        const bool inside = component.contains(50.0f, 40.0f);
        const bool outside = !component.contains(200.0f, 40.0f);
        record("contains rejects points outside the rect",
               inside && outside,
               std::string("inside=") + (inside ? "true" : "false") +
                   " outside=" + (outside ? "true" : "false"));
    }

    // A child's absolute position is its own plus the parent's; the chargen
    // rows rely on this to land their hit rects.
    {
        auto parent = std::make_shared<UIComponent>("parent");
        auto child = std::make_shared<UIComponent>("child");
        parent->initialize();
        child->initialize();
        parent->setPosition(100.0f, 200.0f);
        parent->setSize(400.0f, 300.0f);
        child->setPosition(10.0f, 20.0f);
        child->setSize(50.0f, 30.0f);
        parent->addChild(child);
        const glm::vec2 abs = child->getAbsolutePosition();
        const bool offset = abs.x == 110.0f && abs.y == 220.0f;
        record("child absolute position includes the parent",
               offset,
               "abs=" + std::to_string(abs.x) + "," + std::to_string(abs.y));
    }

    // #353: closing a dialogue must stop rendering before any topic-list
    // dereference; the guard is an explicit closed-state check, not only a
    // null-pointer check.
    {
        UIDialogue ui("dialogue");
        TextRenderer textRenderer;
        ui.initialize(&textRenderer);
        auto dialogue = std::make_shared<Dialogue>();
        dialogue->npcName = "M'aiq the Liar";
        dialogue->addTopic(DialogueTopic("topic", "Topic", "Response"));
        ui.openDialogue(dialogue);
        const bool active = ui.hasDialogue();
        dialogue->end();
        const bool inactiveRejected =
            !canRenderDialogueState(true, true, dialogue->isActive);
        ui.closeDialogue();
        const bool closed = !ui.hasDialogue();
        ui.render();  // with a live textRenderer: must return before dereferencing currentDialogue
        record("closed dialogue render returns safely",
               active && inactiveRejected && closed,
               std::string("active=") + (active ? "true" : "false") +
                   " inactiveRejected=" + (inactiveRejected ? "true" : "false") +
                   " closed=" + (closed ? "true" : "false"));
    }

    return getFailCount() == 0;
}
