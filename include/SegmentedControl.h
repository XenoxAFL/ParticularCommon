#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

//==============================================================================
// Pillenförmiger Segment-Schalter für einen Choice-Parameter (z. B. "MONO | L/R | M/S").
// Beschriftung in Großbuchstaben, in der übergebenen Schrift.
class SegmentedControl : public juce::Component
{
public:
    SegmentedControl (juce::AudioProcessorValueTreeState& state, const juce::String& paramID,
                      const juce::StringArray& segmentLabels, const juce::Typeface::Ptr& typeface)
        : labels (segmentLabels),
          font (juce::FontOptions (typeface).withHeight (11.0f).withKerningFactor (0.06f)),
          attachment (*state.getParameter (paramID), [this] (float v) { setSelected ((int) std::lround (v)); })
    {
        for (auto& l : labels)
            l = l.toUpperCase();

        attachment.sendInitialUpdate();
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }

    int getPreferredWidth() const
    {
        int widest = 0;

        for (const auto& l : labels)
            widest = juce::jmax (widest, juce::GlyphArrangement::getStringWidthInt (font, l));

        return (widest + 24) * labels.size() + 4;
    }

    void paint (juce::Graphics& g) override
    {
        const auto b = getLocalBounds().toFloat();
        const int n = labels.size();

        g.setColour (juce::Colour (0xff1a1a1d));
        g.fillRoundedRectangle (b, b.getHeight() * 0.5f);
        g.setColour (juce::Colour (0xff2c2c31));
        g.drawRoundedRectangle (b.reduced (0.5f), b.getHeight() * 0.5f, 1.0f);

        const float segW = b.getWidth() / (float) juce::jmax (1, n);
        g.setFont (font);

        for (int i = 0; i < n; ++i)
        {
            const auto seg = juce::Rectangle<float> (b.getX() + segW * (float) i, b.getY(), segW, b.getHeight()).reduced (3.0f);

            if (i == selected)
            {
                g.setColour (juce::Colour (0xff3a3a40));
                g.fillRoundedRectangle (seg, seg.getHeight() * 0.5f);
            }
            else if (i == hovered)
            {
                g.setColour (juce::Colours::white.withAlpha (0.06f));
                g.fillRoundedRectangle (seg, seg.getHeight() * 0.5f);
            }

            g.setColour (juce::Colours::white.withAlpha (i == selected ? 0.95f : 0.5f));
            g.drawText (labels[i], seg.toNearestInt(), juce::Justification::centred);
        }
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        const int idx = indexAt (e.position);

        if (idx >= 0)
            attachment.setValueAsCompleteGesture ((float) idx);
    }

    void mouseMove (const juce::MouseEvent& e) override
    {
        const int idx = indexAt (e.position);

        if (idx != hovered)
        {
            hovered = idx;
            repaint();
        }
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        hovered = -1;
        repaint();
    }

private:
    int indexAt (juce::Point<float> p) const
    {
        const int n = labels.size();

        if (n == 0 || getWidth() <= 0)
            return -1;

        return juce::jlimit (0, n - 1, (int) (p.x / ((float) getWidth() / (float) n)));
    }

    void setSelected (int index)
    {
        selected = juce::jlimit (0, juce::jmax (0, labels.size() - 1), index);
        repaint();
    }

    juce::StringArray labels;
    juce::Font font;
    int selected = 0;
    int hovered  = -1;
    juce::ParameterAttachment attachment;   // zuletzt: ruft setSelected() auf

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SegmentedControl)
};
