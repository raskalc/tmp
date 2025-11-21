#include "editor.h"

#include <plane_instance.h>
#include <qt_resstream.h>

SketchEditor::SketchEditor(const ObjectList<MathSketch*>& listSketch) : m_listSketch(listSketch) {}
SketchEditor::~SketchEditor() {}

bool SketchEditor::HitTest(const MbCartPoint& point, double trapSize) {
    // Очищаем предыдущие результаты поиска
    m_proc_group.clear();

    for (auto it = m_listSketch.begin(); it != m_listSketch.end(); ++it) {
        MathSketch* pSketch = *it;
        std::list<SketchItem*> found = pSketch->FindItems(point, trapSize);
        if (!found.empty())
            m_proc_group.insert(m_proc_group.end(), found.begin(), found.end());
    }
    return !m_proc_group.empty();
}

void SketchEditor::Select() {
    if (m_selected_item)
        m_selected_item->Select(false);

    m_selected_item = nullptr;

    if (!m_proc_group.empty()) {
        m_selected_item = m_proc_group.front();
        m_selected_item->Select(true);
    }
}

void SketchEditor::Highlight() {
    if (m_highlighted_item)
        m_highlighted_item->Highlight(false);

    m_highlighted_item = nullptr;

    if (!m_proc_group.empty()) {
        m_highlighted_item = m_proc_group.front();
        m_highlighted_item->Highlight(true);
    }
}
