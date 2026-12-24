#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <vector>

//==============================================================================
// Gemeinsamer Look aller Particular-Sound-Plugins (Vorbild: outSIDer):
// dunkle, gebürstete Metallflächen (eloxiertes Alu) mit Schrauben, orangener
// Akzent, Rahmen für Titel und Logo, bunter Streifen unter dem Kopfbereich.
// Diese Datei hat keine weiteren Abhängigkeiten und lässt sich 1:1 kopieren.
//
// Wer hier etwas ändert, ändert den Look aller Plugins, die ParticularCommon
// einbinden (nach deren nächstem Build).
namespace ParticularStyle
{
    inline const juce::Colour windowColour { 0xff0e0e0f };
    inline const juce::Colour accent       { 0xffe8954a };   // Orange wie outSIDer
    inline const juce::Colour accentHi     { 0xfff2b47a };
    inline const juce::Colour panelBorder  { 0xff222222 };
    inline const juce::Colour frameBorder  { 0xff2c2c2c };   // Rahmen um Titel/Logo, Pillen

    //==========================================================================
    // Gebürstetes Metall: waagerechte Schliffspuren, einzelne Kratzer, nahtlos
    // kachelbar. Doppelte Auflösung (für Retina) – mit fillBrushed() zeichnen.
    inline const juce::Image& brushedTile2x()
    {
        using namespace juce;
        static const Image tile = []
        {
            constexpr int W = 1024, H = 512, blurR = 48;
            Image img (Image::ARGB, W, H, true);
            Random rnd (0xB125);
            std::vector<float> noise ((size_t) W), streak ((size_t) W);

            Image::BitmapData bd (img, Image::BitmapData::writeOnly);
            float rowDrift = 0.0f;
            for (int y = 0; y < H; ++y)
            {
                // Helligkeit wandert langsam von Zeile zu Zeile, dazu ein paar kräftigere Kratzer
                rowDrift = rowDrift * 0.85f + (rnd.nextFloat() * 2.0f - 1.0f) * 0.15f;
                const float rowBase = rowDrift + (rnd.nextFloat() * 2.0f - 1.0f) * 0.35f;
                const bool scratch = rnd.nextFloat() < 0.04f;

                for (auto& n : noise) n = rnd.nextFloat() * 2.0f - 1.0f;

                // waagerecht verwischen, mit Umlauf, damit die Kachel nahtlos ist
                float acc = 0.0f;
                for (int k = -blurR; k <= blurR; ++k) acc += noise[(size_t) ((k + W) % W)];
                for (int x = 0; x < W; ++x)
                {
                    streak[(size_t) x] = acc / (float) (2 * blurR + 1);
                    acc += noise[(size_t) ((x + blurR + 1) % W)] - noise[(size_t) ((x - blurR + W) % W)];
                }

                for (int x = 0; x < W; ++x)
                {
                    float v = rowBase * 0.55f + streak[(size_t) x] * 9.0f + (rnd.nextFloat() * 2.0f - 1.0f) * 0.18f;
                    if (scratch) v += 0.55f;
                    const float a = jlimit (0.0f, 1.0f, std::abs (v) * 0.055f);
                    const uint8 c = v > 0.0f ? 255 : 0;
                    bd.setPixelColour (x, y, Colour (c, c, c, a));
                }
            }
            return img;
        }();
        return tile;
    }

    // Dieselbe Struktur in einfacher Auflösung, für setTiledImageFill (..., 1.0f)
    inline const juce::Image& brushedTexture()
    {
        static const juce::Image tex = brushedTile2x().rescaled (512, 256, juce::Graphics::highResamplingQuality);
        return tex;
    }

    // Füllt eine Fläche mit der gebürsteten Struktur (scharf auch auf Retina)
    inline void fillBrushed (juce::Graphics& g, juce::Rectangle<float> area, juce::Point<float> origin = {})
    {
        g.setFillType (juce::FillType (brushedTile2x(), juce::AffineTransform::scale (0.5f).translated (origin)));
        g.fillRect (area);
    }

    //==========================================================================
    // Kleine dunkle Kreuzschlitz-Schraube (Panel-Ecken, Titel- und Logo-Rahmen)
    inline void drawScrew (juce::Graphics& g, juce::Point<float> c, float r, float angle)
    {
        using namespace juce;
        auto body = Rectangle<float> (r * 2.0f, r * 2.0f).withCentre (c);
        g.setGradientFill (ColourGradient (Colour (0xff3a3a3a), c.x, body.getY(), Colour (0xff161616), c.x, body.getBottom(), false));
        g.fillEllipse (body);
        g.setColour (Colour (0xff0a0a0a));
        g.drawEllipse (body, 0.8f);
        g.setColour (Colour (0xff0b0b0b));
        const auto t = AffineTransform::rotation (angle).translated (c);
        Path p;
        p.addRectangle (-r * 0.62f, -0.6f, r * 1.24f, 1.2f);
        p.addRectangle (-0.6f, -r * 0.62f, 1.2f, r * 1.24f);
        g.fillPath (p, t);
        g.setColour (Colours::white.withAlpha (0.10f));
        g.drawEllipse (body.reduced (0.9f).translated (0.0f, -0.3f), 0.6f);
    }

    // ältere Schreibweise (feste Größe), bleibt für bestehende Plugins erhalten
    inline void drawScrew (juce::Graphics& g, juce::Point<float> c, float angleRadians)
    {
        drawScrew (g, c, 3.6f, angleRadians);
    }

    //==========================================================================
    // Dunkle gebürstete Metallfläche mit Schrauben in den Ecken
    inline void drawMetalPanel (juce::Graphics& g, juce::Rectangle<float> r, float radius = 14.0f, bool screws = true)
    {
        using namespace juce;
        g.setGradientFill (ColourGradient (Colour (0xff1d1d1e), r.getX(), r.getY(), Colour (0xff121213), r.getX(), r.getBottom(), false));
        g.fillRoundedRectangle (r, radius);
        {
            Graphics::ScopedSaveState s (g);
            Path clip;
            clip.addRoundedRectangle (r, radius);
            g.reduceClipRegion (clip);

            fillBrushed (g, r, r.getPosition());

            // zu den Ecken hin dezenter: der Grundton legt sich über die Schliffspuren
            const Colour base (0xff171718);
            ColourGradient fade (base.withAlpha (0.0f), r.getCentreX(), r.getCentreY(),
                                 base.withAlpha (0.75f), r.getX(), r.getY(), true);
            fade.addColour (0.55, base.withAlpha (0.0f));
            g.setFillType (FillType (fade).transformed (AffineTransform::scale (1.0f, r.getHeight() / jmax (1.0f, r.getWidth()),
                                                                                  r.getCentreX(), r.getCentreY())));
            g.fillRect (r);

            // breiter, weicher Glanzstreifen wie Licht auf gebürstetem Alu
            ColourGradient sheen (Colours::transparentWhite, r.getX(), r.getY(), Colours::transparentWhite, r.getRight(), r.getBottom(), false);
            sheen.addColour (0.30, Colours::white.withAlpha (0.000f));
            sheen.addColour (0.46, Colours::white.withAlpha (0.045f));
            sheen.addColour (0.62, Colours::white.withAlpha (0.000f));
            g.setGradientFill (sheen);
            g.fillRect (r);

            // Lichtkante oben, Schatten unten
            g.setGradientFill (ColourGradient (Colours::white.withAlpha (0.06f), r.getX(), r.getY(),
                                               Colours::transparentWhite, r.getX(), r.getY() + 18.0f, false));
            g.fillRect (r.withHeight (18.0f));
            g.setGradientFill (ColourGradient (Colours::transparentBlack, r.getX(), r.getBottom() - 24.0f,
                                               Colours::black.withAlpha (0.25f), r.getX(), r.getBottom(), false));
            g.fillRect (r.withTop (r.getBottom() - 24.0f));
        }

        g.setColour (panelBorder);
        g.drawRoundedRectangle (r, radius, 1.0f);
        g.setColour (Colours::white.withAlpha (0.06f));
        g.drawLine (r.getX() + radius, r.getY() + 1.0f, r.getRight() - radius, r.getY() + 1.0f, 1.0f);

        if (screws && r.getWidth() > 120.0f && r.getHeight() > 60.0f)
        {
            const float m = 9.0f, sr = 3.6f;
            drawScrew (g, { r.getX() + m,     r.getY() + m },      sr, 0.35f);
            drawScrew (g, { r.getRight() - m, r.getY() + m },      sr, 1.10f);
            drawScrew (g, { r.getX() + m,     r.getBottom() - m }, sr, 0.80f);
            drawScrew (g, { r.getRight() - m, r.getBottom() - m }, sr, 0.15f);
        }
    }

    //==========================================================================
    // Schwarzer Rahmen mit zwei Schrauben – für den Titel links und das Logo rechts
    // (outSIDer/eCLIPse: 262 x 56 px, 32 px vom Rand, 22 px von oben)
    inline void drawBadge (juce::Graphics& g, juce::Rectangle<float> r, bool highlighted = false)
    {
        using namespace juce;
        r = r.reduced (0.5f);
        g.setColour (Colours::black);
        g.fillRoundedRectangle (r, 10.0f);
        g.setColour (highlighted ? accent.withAlpha (0.6f) : frameBorder);
        g.drawRoundedRectangle (r, 10.0f, 1.0f);
        drawScrew (g, { r.getX() + 6.5f,     r.getCentreY() }, 2.6f, 0.9f);
        drawScrew (g, { r.getRight() - 6.5f, r.getCentreY() }, 2.6f, 0.3f);
    }

    //==========================================================================
    // Eingelassene dunkle Fläche (Anzeige, Tabelle) auf einer Metallfläche
    inline void drawRecess (juce::Graphics& g, juce::Rectangle<float> r, float radius = 6.0f)
    {
        g.setColour (juce::Colour (0xff09090a));
        g.fillRoundedRectangle (r, radius);
        g.setColour (juce::Colour (0xff000000));
        g.drawRoundedRectangle (r.translated (0.0f, -0.5f).reduced (0.5f), radius, 1.0f);
        g.setColour (juce::Colour (0x14ffffff));
        g.drawRoundedRectangle (r.expanded (0.5f), radius, 1.0f);
    }

    //==========================================================================
    // Bunter Streifen unter dem Kopfbereich
    inline void drawColourStrip (juce::Graphics& g, juce::Rectangle<float> r)
    {
        static const juce::Colour colours[] = {
            juce::Colour (0xff8a4a3c), juce::Colour (0xffa86a5a), juce::Colour (0xff8a6a3a), juce::Colour (0xffb0b45a),
            juce::Colour (0xff86b46a), juce::Colour (0xff4e8a4e), juce::Colour (0xff4f8aa0), juce::Colour (0xff6a4aa8),
            juce::Colour (0xff3e2f7a), juce::Colour (0xff8a4a9a), juce::Colour (0xff8a8a8a), juce::Colour (0xff4a4a4a) };

        constexpr int n = (int) (sizeof (colours) / sizeof (colours[0]));
        constexpr float gap = 3.0f;
        const float w = (r.getWidth() - gap * (n - 1)) / (float) n;

        for (int i = 0; i < n; ++i)
        {
            g.setColour (colours[i]);
            g.fillRoundedRectangle (r.getX() + (float) i * (w + gap), r.getY(), w, r.getHeight(), r.getHeight() * 0.5f);
        }
    }
}
