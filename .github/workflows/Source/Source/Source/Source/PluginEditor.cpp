#include "PluginEditor.h"

void DaftLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                        juce::Slider&)
{
    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (6.0f);
    auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centreX = bounds.getCentreX();
    auto centreY = bounds.getCentreY();
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Ombre portée du potard
    g.setColour (juce::Colours::black.withAlpha (0.75f));
    g.fillEllipse (centreX - radius + 2.0f, centreY - radius + 3.0f, radius * 2.0f, radius * 2.0f);

    // Corps plastique noir mat rétro-futuriste
    juce::ColourGradient bodyGrad (juce::Colour (0xff2b2e33), centreX - radius * 0.5f, centreY - radius * 0.5f,
                                   juce::Colour (0xff0e1013), centreX + radius, centreY + radius, true);
    g.setGradientFill (bodyGrad);
    g.fillEllipse (centreX - radius, centreY - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (juce::Colour (0xff3c424b));
    g.drawEllipse (centreX - radius, centreY - radius, radius * 2.0f, radius * 2.0f, 1.5f);

    // Repère bleu lumineux (glow)
    juce::Path p;
    auto pointerLength = radius * 0.72f;
    auto pointerThickness = 3.0f;
    p.addRoundedRectangle (-pointerThickness * 0.5f, -radius + 3.0f, pointerThickness, pointerLength, 1.5f);
    p.applyTransform (juce::AffineTransform::rotation (angle).translated (centreX, centreY));

    g.setColour (juce::Colour (0xff38bdf8).withAlpha (0.35f));
    g.strokePath (p, juce::PathStrokeType (5.0f));
    g.setColour (juce::Colour (0xff7dd3fc));
    g.fillPath (p);
}

DaftGrungeEditor::DaftGrungeEditor (DaftGrungeProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&laf);
    setSize (1100, 620);

    auto attach = [&](juce::Slider& s, const juce::String& id) {
        setupKnob (s, id);
        sliderAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, id, s));
    };

    attach (satDrive, "satDrive");     attach (satLow, "satLow");       attach (satHigh, "satHigh");
    attach (fuzzDrive, "fuzzDrive");   attach (fuzzLow, "fuzzLow");     attach (fuzzHigh, "fuzzHigh");
    attach (crunchDrive, "crunchDrive"); attach (crunchLow, "crunchLow"); attach (crunchHigh, "crunchHigh");
    attach (darkLight, "darkLight");   attach (gate, "gate");           attach (bitcrush, "bitcrush");
    attach (mix, "mix");               attach (masterIn, "inGain");     attach (masterOut, "outGain");
    attach (killSpeed, "killSpeed");   attach (pitchDepth, "pitchDepth"); attach (pitchSpeed, "pitchSpeed");
    attach (revDuration, "revDuration"); attach (tranceRate, "tranceRate"); attach (tranceDepth, "tranceDepth");
    attach (stutterRate, "stutterRate"); attach (reduxDecim, "reduxDecim"); attach (tapeStop, "tapeStop");

    for (auto* b : { &screamerBtn, &holdBtn, &bypassBtn })
    {
        b->setColour (juce::ToggleButton::textColourId, juce::Colour (0xff7dd3fc));
        addAndMakeVisible (*b);
    }
    btnAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.apvts, "screamer", screamerBtn));
    btnAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.apvts, "hold", holdBtn));
    btnAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.apvts, "bypass", bypassBtn));

    startTimerHz (30);
}

DaftGrungeEditor::~DaftGrungeEditor()
{
    setLookAndFeel (nullptr);
}

void DaftGrungeEditor::setupKnob (juce::Slider& s, const juce::String&)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible (s);
}

void DaftGrungeEditor::timerCallback()
{
    repaint();
}

void DaftGrungeEditor::paint (juce::Graphics& g)
{
    auto blueGlow = juce::Colour (0xff7dd3fc);
    auto pinkTrace = juce::Colour (0xfff472b6);

    // Fond métal noir mat
    g.fillAll (juce::Colour (0xff0b0d10));

    // En-tête
    g.setColour (juce::Colour (0xff14171c));
    g.fillRect (0, 0, getWidth(), 68);
    g.setColour (blueGlow);
    g.setFont (juce::FontOptions (30.0f, juce::Font::bold));
    g.drawFittedText ("DAFT GRUNGE", 0, 12, getWidth(), 36, juce::Justification::centred, 1);

    // Boîtiers en relief (Gauche / Centre / Droite)
    auto drawPanel = [&](juce::Rectangle<int> r, const juce::String& title)
    {
        g.setColour (juce::Colours::black.withAlpha (0.6f));
        g.fillRoundedRectangle (r.toFloat().translated (3.0f, 4.0f), 8.0f);
        g.setColour (juce::Colour (0xff16191f));
        g.fillRoundedRectangle (r.toFloat(), 8.0f);
        g.setColour (juce::Colour (0xff2b313a));
        g.drawRoundedRectangle (r.toFloat(), 8.0f, 1.5f);

        g.setColour (blueGlow);
        g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
        g.drawText (title, r.getX() + 12, r.getY() + 8, r.getWidth() - 24, 22, juce::Justification::centred);
    };

    drawPanel ({ 16, 84, 340, 516 }, "DISTORTION SCULPT");
    drawPanel ({ 372, 84, 356, 516 }, "VISUALISEUR");
    drawPanel ({ 744, 84, 340, 516 }, "CUT & GLITCH MODULATION");

    // Écran CRT au centre
    juce::Rectangle<float> crt (394, 130, 312, 230);
    g.setColour (juce::Colour (0xff07131d));
    g.fillRoundedRectangle (crt, 14.0f);
    g.setColour (blueGlow.withAlpha (0.25f));
    g.drawRoundedRectangle (crt, 14.0f, 3.0f);

    // Grille CRT
    g.setColour (blueGlow.withAlpha (0.12f));
    for (int i = 1; i < 6; ++i)
        g.drawHorizontalLine ((int)(crt.getY() + crt.getHeight() * i / 6.0f), crt.getX() + 6, crt.getRight() - 6);

    // Trace oscilloscope rose
    juce::Path wave;
    int readStart = processor.scopeWritePos.load();
    for (int i = 0; i < DaftGrungeProcessor::scopeSize; ++i)
    {
        float v = processor.scopeData[(readStart + i) % DaftGrungeProcessor::scopeSize];
        float px = crt.getX() + 10.0f + (crt.getWidth() - 20.0f) * (i / (float)(DaftGrungeProcessor::scopeSize - 1));
        float py = crt.getCentreY() - juce::jlimit (-1.0f, 1.0f, v) * (crt.getHeight() * 0.42f);
        if (i == 0) wave.startNewSubPath (px, py);
        else wave.lineTo (px, py);
    }
    g.setColour (pinkTrace.withAlpha (0.35f));
    g.strokePath (wave, juce::PathStrokeType (4.5f));
    g.setColour (pinkTrace);
    g.strokePath (wave, juce::PathStrokeType (1.8f));

    // Barres dB bleu -> violet -> rose sous l'oscilloscope
    auto drawMeter = [&](int y, float level, const juce::String& label)
    {
        g.setColour (blueGlow);
        g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
        g.drawText (label, 396, y, 54, 16, juce::Justification::left);

        juce::Rectangle<float> bar (454, (float)y + 2.0f, 248.0f, 12.0f);
        g.setColour (juce::Colour (0xff0c0f14));
        g.fillRoundedRectangle (bar, 3.0f);

        float clamped = juce::jlimit (0.0f, 1.0f, level);
        juce::ColourGradient grad (juce::Colour (0xff38bdf8), bar.getX(), 0,
                                   juce::Colour (0xfff43f5e), bar.getRight(), 0, false);
        grad.addColour (0.6, juce::Colour (0xffa855f7));
        g.setGradientFill (grad);
        g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * clamped), 3.0f);
    };
    drawMeter (386, processor.inputPeak.load(), "INPUT");
    drawMeter (412, processor.outputPeak.load(), "OUTPUT");
}

void DaftGrungeEditor::resized()
{
    auto placeRow3 = [](juce::Slider& a, juce::Slider& b, juce::Slider& c, int x, int y) {
        a.setBounds (x, y, 78, 78);
        b.setBounds (x + 90, y, 78, 78);
        c.setBounds (x + 180, y, 78, 78);
    };

    // Colonne gauche
    screamerBtn.setBounds (28, 128, 92, 24);
    placeRow3 (satDrive, satLow, satHigh, 96, 128);
    placeRow3 (fuzzDrive, fuzzLow, fuzzHigh, 96, 232);
    placeRow3 (crunchDrive, crunchLow, crunchHigh, 96, 336);
    darkLight.setBounds (28, 466, 72, 72);
    gate.setBounds (106, 466, 72, 72);
    bitcrush.setBounds (184, 466, 72, 72);
    mix.setBounds (262, 466, 72, 72);
    holdBtn.setBounds (140, 550, 90, 28);

    // Centre (sous les barres dB)
    masterIn.setBounds (420, 470, 86, 86);
    masterOut.setBounds (596, 470, 86, 86);
    bypassBtn.setBounds (950, 22, 110, 24);

    // Colonne droite
    killSpeed.setBounds (766, 130, 86, 86);
    pitchDepth.setBounds (870, 130, 86, 86);
    pitchSpeed.setBounds (974, 130, 86, 86);
    revDuration.setBounds (766, 260, 86, 86);
    tranceRate.setBounds (870, 260, 86, 86);
    tranceDepth.setBounds (974, 260, 86, 86);
    stutterRate.setBounds (766, 390, 86, 86);
    reduxDecim.setBounds (870, 390, 86, 86);
    tapeStop.setBounds (974, 390, 86, 86);
}
