#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "ParticularStyle.h"

//==============================================================================
// Preset-Leiste im Kopf: [<] Name [v] [>]. Werks-Presets sind fest eingebaut,
// eigene Presets liegen als XML-Dateien im Benutzer-Ordner.
class PresetBar : public juce::Component
{
public:
    PresetBar (juce::AudioProcessorValueTreeState& s, const juce::Typeface::Ptr& face)
        : apvts (s), font (juce::FontOptions (face).withHeight (11.0f).withKerningFactor (0.06f))
    {
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }

    static juce::File getUserFolder()
    {
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                   .getChildFile ("Particular-Sound").getChildFile ("Spectrum Analyzer").getChildFile ("Presets");
    }

    void paint (juce::Graphics& g) override
    {
        const auto b = getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff111113));
        g.fillRoundedRectangle (b, b.getHeight() * 0.5f);
        g.setColour (juce::Colour (0xff2c2c30));
        g.drawRoundedRectangle (b.reduced (0.5f), b.getHeight() * 0.5f, 1.0f);

        g.setColour (juce::Colours::white.withAlpha (0.6f));
        {
            const auto l = arrowLeft().toFloat().getCentre(), r = arrowRight().toFloat().getCentre();
            g.drawLine (l.x + 2.5f, l.y - 4.0f, l.x - 1.5f, l.y, 1.5f);
            g.drawLine (l.x - 1.5f, l.y, l.x + 2.5f, l.y + 4.0f, 1.5f);
            g.drawLine (r.x - 2.5f, r.y - 4.0f, r.x + 1.5f, r.y, 1.5f);
            g.drawLine (r.x + 1.5f, r.y, r.x - 2.5f, r.y + 4.0f, 1.5f);
        }

        g.setColour (juce::Colours::white.withAlpha (0.4f));
        g.setFont (juce::Font (font).withHeight (9.0f));
        g.drawText ("PRESET", getLocalBounds().withTrimmedLeft (44).withWidth (50), juce::Justification::centredLeft);

        g.setColour (juce::Colours::white.withAlpha (0.92f));
        g.setFont (font);
        g.drawText (currentName(), getLocalBounds().withTrimmedLeft (98).withTrimmedRight (46), juce::Justification::centredLeft);
        g.setColour (ParticularStyle::accent);
        {
            const auto c = getLocalBounds().withTrimmedRight (32).removeFromRight (20).toFloat().getCentre();
            juce::Path tri;
            tri.addTriangle (c.x - 4.0f, c.y - 2.0f, c.x + 4.0f, c.y - 2.0f, c.x, c.y + 3.0f);
            g.fillPath (tri);
        }
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        if (! e.mouseWasClicked())
            return;

        if (arrowLeft().contains (e.getPosition()))        step (-1);
        else if (arrowRight().contains (e.getPosition()))  step (+1);
        else                                               showMenu();
    }

private:
    struct Entry { juce::String name; juce::File file; int factoryIndex; };

    juce::Rectangle<int> arrowLeft()  const { return { 8, 0, 28, getHeight() }; }
    juce::Rectangle<int> arrowRight() const { return { getWidth() - 36, 0, 28, getHeight() }; }

    juce::String currentName() const
    {
        const auto n = apvts.state.getProperty ("presetName", "Default").toString();
        return n.isEmpty() ? juce::String ("Default") : n;
    }

    //------------------------------------------------------------------ Werks-Presets
    struct Values { const char* name; int mode, fft, tilt, smooth, tuning, db, target; bool peaks, spectro, markers; double lo, hi; };

    static const std::vector<Values>& factory()
    {
        static const std::vector<Values> list = {
            { "Default",        1, 1, 0, 0, 0, 3, 0, true,  false, false, 20.0,  20000.0 },
            { "Mix Overview",   1, 1, 2, 1, 0, 2, 2, true,  false, false, 20.0,  20000.0 },
            { "Mastering M/S",  2, 2, 1, 2, 0, 2, 1, true,  false, true,  20.0,  20000.0 },
            { "Bass Focus",     0, 2, 0, 1, 0, 2, 0, true,  false, true,  20.0,  400.0   },
            { "Tuning",         0, 2, 0, 0, 0, 1, 0, false, false, true,  50.0,  2000.0  },
            { "Vocal Range",    0, 2, 1, 1, 0, 2, 0, true,  false, true,  100.0, 8000.0  },
            { "Spectrogram",    1, 1, 1, 1, 0, 2, 0, false, true,  false, 20.0,  20000.0 },
        };
        return list;
    }

    void setChoice (const char* id, int index)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 ((float) index));
    }

    void applyFactory (int i)
    {
        const auto& v = factory()[(size_t) i];
        setChoice ("mode", v.mode);     setChoice ("fftSize", v.fft);   setChoice ("tilt", v.tilt);
        setChoice ("smoothing", v.smooth); setChoice ("tuning", v.tuning); setChoice ("dbRange", v.db);
        setChoice ("target", v.target);
        setChoice ("peaks", v.peaks ? 1 : 0); setChoice ("spectrogram", v.spectro ? 1 : 0);
        setChoice ("markers", v.markers ? 1 : 0);
        apvts.state.setProperty ("viewLo", v.lo, nullptr);
        apvts.state.setProperty ("viewHi", v.hi, nullptr);
        apvts.state.setProperty ("presetName", v.name, nullptr);
        repaint();
    }

    //------------------------------------------------------------------ eigene Presets
    static constexpr const char* ids[] = { "mode", "fftSize", "tilt", "smoothing", "tuning", "dbRange", "target",
                                           "peaks", "spectrogram", "markers" };

    void saveUser (const juce::String& rawName)
    {
        const auto name = juce::File::createLegalFileName (rawName.trim());

        if (name.isEmpty())
            return;

        juce::XmlElement xml ("Preset");
        xml.setAttribute ("name", name);

        for (auto* id : ids)
            if (auto* v = apvts.getRawParameterValue (id))
                xml.setAttribute (id, (double) v->load());

        xml.setAttribute ("viewLo", (double) apvts.state.getProperty ("viewLo", 20.0));
        xml.setAttribute ("viewHi", (double) apvts.state.getProperty ("viewHi", 20000.0));

        auto folder = getUserFolder();
        folder.createDirectory();
        xml.writeTo (folder.getChildFile (name + ".xml"));
        apvts.state.setProperty ("presetName", name, nullptr);
        repaint();
    }

    void applyUser (const juce::File& file)
    {
        if (auto xml = juce::parseXML (file))
        {
            for (auto* id : ids)
                if (xml->hasAttribute (id))
                    if (auto* p = apvts.getParameter (id))
                        p->setValueNotifyingHost (p->convertTo0to1 ((float) xml->getDoubleAttribute (id)));

            apvts.state.setProperty ("viewLo", xml->getDoubleAttribute ("viewLo", 20.0), nullptr);
            apvts.state.setProperty ("viewHi", xml->getDoubleAttribute ("viewHi", 20000.0), nullptr);
            apvts.state.setProperty ("presetName", file.getFileNameWithoutExtension(), nullptr);
            repaint();
        }
    }

    std::vector<Entry> allEntries() const
    {
        std::vector<Entry> list;

        for (size_t i = 0; i < factory().size(); ++i)
            list.push_back ({ factory()[i].name, {}, (int) i });

        auto files = getUserFolder().findChildFiles (juce::File::findFiles, false, "*.xml");
        files.sort();

        for (auto& f : files)
            list.push_back ({ f.getFileNameWithoutExtension(), f, -1 });

        return list;
    }

    void step (int dir)
    {
        const auto list = allEntries();
        int idx = 0;

        for (size_t i = 0; i < list.size(); ++i)
            if (list[i].name == currentName())
                idx = (int) i;

        const auto& e = list[(size_t) ((idx + dir + (int) list.size()) % (int) list.size())];
        load (e);
    }

    void load (const Entry& e)
    {
        if (e.factoryIndex >= 0) applyFactory (e.factoryIndex);
        else                      applyUser (e.file);
    }

    void showMenu()
    {
        const auto list = allEntries();
        juce::PopupMenu menu;
        menu.addSectionHeader ("Factory");
        int userStart = -1;

        for (size_t i = 0; i < list.size(); ++i)
        {
            if (list[i].factoryIndex < 0 && userStart < 0)
            {
                userStart = (int) i;
                menu.addSeparator();
                menu.addSectionHeader ("User");
            }

            menu.addItem ((int) i + 1, list[i].name, true, list[i].name == currentName());
        }

        menu.addSeparator();
        menu.addItem (1000, "Save current settings as...");
        menu.addItem (1001, "Show preset folder");

        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this).withMinimumWidth (getWidth()),
                            [safe = juce::Component::SafePointer<PresetBar> (this), list] (int result)
                            {
                                if (safe == nullptr || result == 0)
                                    return;

                                if (result == 1000)       safe->askName();
                                else if (result == 1001)  { PresetBar::getUserFolder().createDirectory(); PresetBar::getUserFolder().revealToUser(); }
                                else                      safe->load (list[(size_t) result - 1]);
                            });
    }

    void askName()
    {
        auto* w = new juce::AlertWindow ("Save preset", "Name of the preset:", juce::MessageBoxIconType::NoIcon, this);
        w->addTextEditor ("name", currentName() == "Default" ? juce::String() : currentName());
        w->addButton ("Save", 1, juce::KeyPress (juce::KeyPress::returnKey));
        w->addButton ("Cancel", 0, juce::KeyPress (juce::KeyPress::escapeKey));

        w->enterModalState (true, juce::ModalCallbackFunction::create (
            [safe = juce::Component::SafePointer<PresetBar> (this), w] (int r)
            {
                if (r == 1 && safe != nullptr)
                    safe->saveUser (w->getTextEditorContents ("name"));
            }), true);
    }

    juce::AudioProcessorValueTreeState& apvts;
    juce::Font font;
};
