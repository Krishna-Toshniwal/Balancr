#include "CustomLookAndFeel.h"
#include "BinaryData.h"
#include <cmath>

juce::Typeface::Ptr CustomLookAndFeel::getVarelaTypeface()
{
    static juce::Typeface::Ptr typeface = juce::Typeface::createSystemTypefaceFor (
        BinaryData::VarelaRoundRegular_ttf,
        BinaryData::VarelaRoundRegular_ttfSize);
    return typeface;
}

juce::FontOptions PaperTheme::makeFont (float height, bool bold)
{
    juce::ignoreUnused (bold);
    return juce::FontOptions (CustomLookAndFeel::getVarelaTypeface()).withHeight (height * 1.16f);
}

CustomLookAndFeel::CustomLookAndFeel()
{
    setDefaultSansSerifTypeface (getVarelaTypeface());

    setColour (juce::Label::textColourId, PaperTheme::C::inkBlack);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxTextColourId, PaperTheme::C::inkBlack);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);

    setColour (juce::ComboBox::backgroundColourId, PaperTheme::C::paperCard);
    setColour (juce::ComboBox::outlineColourId, PaperTheme::C::inkBorder);
    setColour (juce::ComboBox::focusedOutlineColourId, PaperTheme::C::inkTerracotta);
    setColour (juce::ComboBox::textColourId, PaperTheme::C::inkBlack);
    setColour (juce::ComboBox::arrowColourId, PaperTheme::C::inkBlack);

    setColour (juce::TextButton::buttonColourId, PaperTheme::C::paperCard);
    setColour (juce::TextButton::buttonOnColourId, PaperTheme::C::paperButtonOn);
    setColour (juce::TextButton::textColourOffId, PaperTheme::C::inkMuted);
    setColour (juce::TextButton::textColourOnId, PaperTheme::C::inkTerracotta);

    setColour (juce::ToggleButton::textColourId, PaperTheme::C::inkBlack);
    setColour (juce::ToggleButton::tickColourId, PaperTheme::C::inkTerracotta);

    setColour (juce::PopupMenu::backgroundColourId, juce::Colours::transparentBlack);
    setColour (juce::PopupMenu::textColourId, PaperTheme::C::inkBlack);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, PaperTheme::C::paperButtonOn);
    setColour (juce::PopupMenu::highlightedTextColourId, PaperTheme::C::inkBlack);
    setColour (juce::PopupMenu::headerTextColourId, PaperTheme::C::inkMuted);
}

void CustomLookAndFeel::drawSketchRect (juce::Graphics& g, const juce::Rectangle<float>& bounds, float cornerRadius, juce::Colour strokeColour, float strokeWidth)
{
    g.setColour (strokeColour.withAlpha (0.22f));
    g.drawRoundedRectangle (bounds, cornerRadius, std::min (strokeWidth, 1.0f));
}

void CustomLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                         juce::Slider& slider)
{
    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().withTrimmedTop (18.0f).withTrimmedBottom (16.0f).reduced (3.0f);
    auto radius = std::min (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    if (radius < 8.0f) return;

    auto toX = bounds.getCentreX();
    auto toY = bounds.getCentreY();
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // 1. Dark Charcoal Knob Body (VATRA style)
    g.setColour (juce::Colour (0xff1b1b1b));
    g.fillEllipse (toX - radius + 2.5f, toY - radius + 2.5f, (radius - 2.5f) * 2.0f, (radius - 2.5f) * 2.0f);

    // Subtle metallic outer rim
    g.setColour (juce::Colour (0xff363636));
    g.drawEllipse (toX - radius + 2.5f, toY - radius + 2.5f, (radius - 2.5f) * 2.0f, (radius - 2.5f) * 2.0f, 1.5f);

    // 2. Hand-drawn Background Track Ring
    juce::Path bgTrack;
    bgTrack.addCentredArc (toX, toY, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (PaperTheme::C::inkFaint);
    g.strokePath (bgTrack, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Tick marks around dial
    for (int i = 0; i <= 6; ++i)
    {
        float tickFrac = i / 6.0f;
        float tickAngle = rotaryStartAngle + tickFrac * (rotaryEndAngle - rotaryStartAngle);
        float tStartX = toX + (radius + 2.0f) * std::sin (tickAngle);
        float tStartY = toY - (radius + 2.0f) * std::cos (tickAngle);
        float tEndX = toX + (radius + 4.5f) * std::sin (tickAngle);
        float tEndY = toY - (radius + 4.5f) * std::cos (tickAngle);

        g.setColour (PaperTheme::C::inkMuted.withAlpha (0.6f));
        g.drawLine (tStartX, tStartY, tEndX, tEndY, 1.0f);
    }

    // 3. Hand-drawn Active Ink Arc
    auto activeColor = slider.findColour (juce::Slider::rotarySliderFillColourId);
    if (activeColor.isTransparent())
        activeColor = PaperTheme::C::inkBlack;

    if (sliderPos > 0.005f)
    {
        juce::Path trackPath;
        trackPath.addCentredArc (toX, toY, radius, radius, 0.0f, rotaryStartAngle, angle, true);

        // Pencil stroke shadow
        g.setColour (activeColor.withAlpha (0.25f));
        g.strokePath (trackPath, juce::PathStrokeType (4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        g.setColour (activeColor);
        g.strokePath (trackPath, juce::PathStrokeType (2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // 4. Orange Indicator Tick (VATRA style)
    float lineLength = radius * 0.35f;
    float lineStartX = toX + (radius - 4.5f) * std::sin (angle);
    float lineStartY = toY - (radius - 4.5f) * std::cos (angle);
    float lineEndX = toX + (radius - 4.5f - lineLength) * std::sin (angle);
    float lineEndY = toY - (radius - 4.5f - lineLength) * std::cos (angle);

    g.setColour (PaperTheme::C::inkTerracotta);
    g.drawLine (lineStartX, lineStartY, lineEndX, lineEndY, 2.8f);

    // 5. Handwritten Value Above Dial
    juce::String valText;
    juce::String unitText;
    juce::String labelText = slider.getName().toUpperCase();

    float val = static_cast<float> (slider.getValue());
    if (labelText.containsIgnoreCase ("FREQ") || labelText.containsIgnoreCase ("CUT") || labelText.containsIgnoreCase ("SPLIT") || labelText.containsIgnoreCase ("BASS"))
    {
        if (val >= 1000.0f) valText = juce::String (val / 1000.0f, 1) + "k";
        else valText = juce::String (val, 0);
        unitText = "Hz";
    }
    else if (labelText.containsIgnoreCase ("GAIN") || labelText.containsIgnoreCase ("THR") || labelText.containsIgnoreCase ("DRIVE") || labelText.containsIgnoreCase ("CEIL"))
    {
        valText = (val > 0 ? "+" : "") + juce::String (val, 1);
        unitText = "dB";
    }
    else if (labelText.containsIgnoreCase ("ATK") || labelText.containsIgnoreCase ("REL"))
    {
        valText = juce::String (val, 0);
        unitText = "ms";
    }
    else if (labelText.containsIgnoreCase ("RAT"))
    {
        valText = juce::String (val, 1) + ":1";
        unitText = "";
    }
    else if (labelText.containsIgnoreCase ("WIDTH") || labelText.containsIgnoreCase ("MIX") || labelText.containsIgnoreCase ("WARM"))
    {
        valText = juce::String (static_cast<int> (val * 100.0f));
        unitText = "%";
    }
    else
    {
        valText = juce::String (val, 2);
        unitText = "";
    }

    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    int valW = g.getCurrentFont().getStringWidth (valText);

    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.0f, juce::Font::plain));
    int unitW = unitText.isEmpty() ? 0 : g.getCurrentFont().getStringWidth (unitText) + 2;

    int totalW = valW + unitW;
    int startValX = juce::roundToInt (toX - totalW * 0.5f);

    g.setColour (PaperTheme::C::inkBlack);
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText (valText, startValX, juce::roundToInt (toY - radius - 16.0f), valW, 16, juce::Justification::left, false);

    if (unitW > 0)
    {
        g.setColour (PaperTheme::C::inkMuted);
        g.setFont (juce::FontOptions (8.0f, juce::Font::plain));
        g.drawText (unitText, startValX + valW + 2, juce::roundToInt (toY - radius - 15.0f), unitW, 16, juce::Justification::left, false);
    }

    // 6. Handwritten Parameter Label Below Dial
    g.setColour (PaperTheme::C::inkMuted.darker (0.2f));
    g.setFont (juce::FontOptions (8.5f, juce::Font::bold));
    g.drawText (labelText, juce::roundToInt (toX - 25.0f), juce::roundToInt (toY + radius + 1.0f), 50, 14, juce::Justification::centred, false);
}

void CustomLookAndFeel::drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float minSliderPos, float maxSliderPos,
                                         juce::Slider::SliderStyle style, juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    auto trackColour = slider.findColour (juce::Slider::trackColourId);
    if (trackColour.isTransparent())
        trackColour = PaperTheme::C::inkTerracotta;

    if (slider.isHorizontal())
    {
        auto bounds = juce::Rectangle<float> (static_cast<float> (x), static_cast<float> (y),
                                             static_cast<float> (width), static_cast<float> (height));
        float trackH = 4.0f;
        auto track = bounds.withSizeKeepingCentre (bounds.getWidth(), trackH);

        g.setColour (PaperTheme::C::paperScreen);
        g.fillRoundedRectangle (track, 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawRoundedRectangle (track, 2.0f, 1.0f);

        auto fillW = juce::jlimit (0.0f, track.getWidth(), sliderPos - track.getX());
        g.setColour (trackColour);
        g.fillRoundedRectangle (track.withWidth (fillW), 2.0f);

        float handleR = 5.0f;
        g.setColour (PaperTheme::C::paperCard);
        g.fillEllipse (sliderPos - handleR, bounds.getCentreY() - handleR, handleR * 2.0f, handleR * 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawEllipse (sliderPos - handleR, bounds.getCentreY() - handleR, handleR * 2.0f, handleR * 2.0f, 1.5f);
    }
    else
    {
        float trackX = x + width * 0.5f;
        float trackW = 4.0f;

        g.setColour (PaperTheme::C::paperScreen);
        g.fillRoundedRectangle (trackX - trackW * 0.5f, static_cast<float> (y), trackW, static_cast<float> (height), 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawRoundedRectangle (trackX - trackW * 0.5f, static_cast<float> (y), trackW, static_cast<float> (height), 2.0f, 1.0f);

        g.setColour (trackColour);
        g.fillRoundedRectangle (trackX - trackW * 0.5f, sliderPos, trackW, (y + height) - sliderPos, 2.0f);

        float handleR = 5.0f;
        g.setColour (PaperTheme::C::paperCard);
        g.fillEllipse (trackX - handleR, sliderPos - handleR, handleR * 2.0f, handleR * 2.0f);
        g.setColour (PaperTheme::C::inkBorder);
        g.drawEllipse (trackX - handleR, sliderPos - handleR, handleR * 2.0f, handleR * 2.0f, 1.5f);
    }
}

void CustomLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                             const juce::Colour& backgroundColour,
                                             bool isMouseOver, bool isButtonDown)
{
    juce::ignoreUnused (g, button, backgroundColour, isMouseOver, isButtonDown);
}

void CustomLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& button,
                                       bool isMouseOver, bool isButtonDown)
{
    juce::ignoreUnused (isButtonDown);
    float fontSize = static_cast<float> (button.getProperties().getWithDefault ("fontSize", 12.5f));
    g.setFont (PaperTheme::C::font (fontSize, true));

    juce::Colour textColor = button.getToggleState()
        ? button.findColour (juce::TextButton::textColourOnId)
        : button.findColour (juce::TextButton::textColourOffId);

    if (isMouseOver && ! button.getToggleState())
        textColor = PaperTheme::C::inkBlack;

    if (button.getClickingTogglesState() && button.getToggleState())
    {
        textColor = PaperTheme::C::inkBlack;
        float lineW = std::min (static_cast<float> (button.getWidth()) * 0.55f, 28.0f);
        float cx = button.getWidth() * 0.5f;
        float ly = static_cast<float> (button.getHeight()) - 2.0f;
        g.setColour (PaperTheme::C::inkBlack);
        g.fillRect (cx - lineW * 0.5f, ly, lineW, 2.0f);
    }

    g.setColour (textColor);
    g.drawText (button.getButtonText(), button.getLocalBounds(), juce::Justification::centred, true);
}

void CustomLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                         bool shouldDrawButtonAsHighlighted,
                                         bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused (shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
    auto bounds = button.getLocalBounds().toFloat();
    bool isOn = button.getToggleState();

    g.setColour (isOn ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted);
    float fontSize = static_cast<float> (button.getProperties().getWithDefault ("fontSize", 12.5f));
    g.setFont (PaperTheme::C::font (fontSize, true));
    g.drawText (button.getButtonText(), 0, 0, button.getWidth(), button.getHeight(), juce::Justification::centred);

    if (isOn)
    {
        float lineW = std::min (bounds.getWidth() * 0.55f, 28.0f);
        g.setColour (PaperTheme::C::inkBlack);
        g.fillRect (bounds.getCentreX() - lineW * 0.5f, bounds.getBottom() - 2.0f, lineW, 2.0f);
    }
}

void CustomLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                                     int buttonX, int buttonY, int buttonW, int buttonH,
                                     juce::ComboBox& box)
{
    juce::ignoreUnused (isButtonDown, buttonX, buttonY, buttonW, buttonH, box);

    float arrowX = width - 10.0f;
    float arrowY = height * 0.5f;
    juce::Path p;
    p.startNewSubPath (arrowX - 4.0f, arrowY - 2.0f);
    p.lineTo (arrowX, arrowY + 2.5f);
    p.lineTo (arrowX + 4.0f, arrowY - 2.0f);

    g.setColour (PaperTheme::C::inkBlack);
    g.strokePath (p, juce::PathStrokeType (1.6f, juce::PathStrokeType::mitered, juce::PathStrokeType::rounded));
}

juce::Font CustomLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    return juce::Font (PaperTheme::C::font (13.5f, true));
}

void CustomLookAndFeel::positionComboBoxText (juce::ComboBox& box, juce::Label& label)
{
    label.setBounds (4, 1, box.getWidth() - 24, box.getHeight() - 2);
    label.setFont (getComboBoxFont (box));
    label.setJustificationType (juce::Justification::centredRight);
}

void CustomLookAndFeel::preparePopupMenuWindow (juce::Component& newWindow)
{
    newWindow.setOpaque (false);
}

void CustomLookAndFeel::drawResizableFrame (juce::Graphics&, int, int, const juce::BorderSize<int>&)
{
    // Suppress sharp rectangular frame JUCE draws on in-window PopupMenus
}

void CustomLookAndFeel::drawPopupMenuBackground (juce::Graphics& g, int width, int height)
{
    auto b = juce::Rectangle<float> (0.0f, 0.0f, static_cast<float> (width), static_cast<float> (height));
    g.setColour (PaperTheme::C::paperBg.darker (0.06f));
    g.fillRoundedRectangle (b, 10.0f);
    g.setColour (PaperTheme::C::inkBorder.withAlpha (0.20f));
    g.drawRoundedRectangle (b.reduced (0.5f), 10.0f, 1.0f);
}

void CustomLookAndFeel::drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area,
                                           bool isSeparator, bool isActive, bool isHighlighted,
                                           bool isTicked, bool hasSubMenu,
                                           const juce::String& text, const juce::String& shortcutKeyText,
                                           const juce::Drawable* icon, const juce::Colour* textColour)
{
    juce::ignoreUnused (hasSubMenu, shortcutKeyText, icon, textColour);

    if (isSeparator)
    {
        auto r = area.reduced (8, 0).toFloat();
        g.setColour (PaperTheme::C::inkBorder.withAlpha (0.18f));
        g.drawHorizontalLine (area.getCentreY(), r.getX(), r.getRight());
        return;
    }

    auto r = area.reduced (4, 1);
    if (isHighlighted && isActive)
    {
        g.setColour (PaperTheme::C::paperButtonOn);
        g.fillRoundedRectangle (r.toFloat(), 3.0f);
    }

    if (isTicked && ! (isHighlighted && isActive))
    {
        g.setColour (PaperTheme::C::inkBlack.withAlpha (0.09f));
        g.fillRoundedRectangle (r.toFloat(), 5.0f);
    }

    g.setColour (isActive ? PaperTheme::C::inkBlack : PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (13.5f, isTicked));
    g.drawFittedText (text, r.withTrimmedLeft (12).withTrimmedRight (12), juce::Justification::centredLeft, 1);
}

void CustomLookAndFeel::drawPopupMenuSectionHeader (juce::Graphics& g, const juce::Rectangle<int>& area,
                                                    const juce::String& sectionName)
{
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (PaperTheme::C::font (11.5f, true));
    g.drawFittedText (sectionName.toUpperCase(), area.reduced (10, 0), juce::Justification::centredLeft, 1);
}

juce::Font CustomLookAndFeel::getPopupMenuFont()
{
    return juce::Font (PaperTheme::C::font (13.5f, false));
}

juce::Typeface::Ptr CustomLookAndFeel::getTypefaceForFont (const juce::Font&)
{
    return getVarelaTypeface();
}

juce::Component* CustomLookAndFeel::getParentComponentForMenuOptions (const juce::PopupMenu::Options& options)
{
    if (auto* target = options.getTargetComponent())
    {
        // Find the main plugin editor / content component inside the window
        for (auto* p = target->getParentComponent(); p != nullptr; p = p->getParentComponent())
        {
            if (p->getParentComponent() == nullptr)
                break;
            if (p->getWidth() >= 900 && p->getHeight() >= 500)
                return p;
        }
        return target->getTopLevelComponent();
    }
    return juce::LookAndFeel_V4::getParentComponentForMenuOptions (options);
}

void CustomLookAndFeel::drawSketchPort (juce::Graphics& g, float centerX, float centerY, float diameter, juce::Colour accentColour)
{
    float radius = diameter * 0.5f;
    juce::Rectangle<float> bounds (centerX - radius, centerY - radius, diameter, diameter);

    g.setColour (PaperTheme::C::paperCard);
    g.fillEllipse (bounds);
    g.setColour (PaperTheme::C::inkBorder);
    g.drawEllipse (bounds, 1.5f);

    // Inner pin
    g.setColour (PaperTheme::C::inkBlack);
    g.fillEllipse (bounds.reduced (diameter * 0.32f));

    if (! accentColour.isTransparent())
    {
        g.setColour (accentColour.withAlpha (0.4f));
        g.drawEllipse (bounds.expanded (2.0f), 1.0f);
    }
}

void CustomLookAndFeel::drawSketchMeter (juce::Graphics& g, const juce::Rectangle<float>& bounds, float level0to1, bool isGainReduction, juce::Colour activeColour)
{
    g.setColour (PaperTheme::C::paperScreen);
    g.fillRoundedRectangle (bounds, 2.0f);
    g.setColour (PaperTheme::C::inkBorder);
    g.drawRoundedRectangle (bounds, 2.0f, 1.0f);

    float val = juce::jlimit (0.0f, 1.0f, level0to1);
    if (val <= 0.001f) return;

    if (isGainReduction)
    {
        float h = bounds.getHeight() * val;
        juce::Rectangle<float> fillArea (bounds.getX() + 0.5f, bounds.getY() + 0.5f, bounds.getWidth() - 1.0f, h);
        g.setColour (PaperTheme::C::inkTerracotta);
        g.fillRoundedRectangle (fillArea, 1.5f);
    }
    else
    {
        float h = bounds.getHeight() * val;
        juce::Rectangle<float> fillArea (bounds.getX() + 0.5f, bounds.getBottom() - h - 0.5f, bounds.getWidth() - 1.0f, h);
        g.setColour (val > 0.85f ? PaperTheme::C::inkTerracotta : (val > 0.65f ? PaperTheme::C::inkAmber : activeColour));
        g.fillRoundedRectangle (fillArea, 1.5f);
    }
}

void CustomLookAndFeel::drawSketchCard (juce::Graphics& g, const juce::Rectangle<float>& bounds, juce::Colour accentColour, const juce::String& title, bool isBypassed)
{
    juce::ignoreUnused (g, bounds, accentColour, title, isBypassed);
}
