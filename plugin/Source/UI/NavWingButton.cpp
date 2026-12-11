#include "NavWingButton.h"

NavWingButton::NavWingButton (Direction dir)
    : direction (dir)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void NavWingButton::setTargetModule (int moduleIndex, const juce::String& name, juce::Colour color)
{
    targetIndex = moduleIndex;
    moduleName = name;
    moduleColor = color;
    repaint();
}

void NavWingButton::mouseEnter (const juce::MouseEvent&)
{
    isHovered = true;
    repaint();
}

void NavWingButton::mouseExit (const juce::MouseEvent&)
{
    isHovered = false;
    isDown = false;
    repaint();
}

void NavWingButton::mouseDown (const juce::MouseEvent&)
{
    isDown = true;
    repaint();
}

void NavWingButton::mouseUp (const juce::MouseEvent&)
{
    if (isDown)
    {
        isDown = false;
        repaint();
        if (onClick)
            onClick();
    }
}

juce::Point<float> NavWingButton::getJackPosition() const
{
    auto bounds = getBounds().toFloat();
    if (direction == Left)
    {
        return juce::Point<float> (bounds.getRight(), bounds.getY() + bounds.getHeight() * 0.5f);
    }
    else
    {
        return juce::Point<float> (bounds.getX(), bounds.getY() + bounds.getHeight() * 0.5f);
    }
}

void NavWingButton::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (2.0f);

    // Slim, elegant rounded capsule
    juce::Colour bgCol = isDown ? PaperTheme::C::paperButtonOn
                                : (isHovered ? PaperTheme::C::paperCardAlt : PaperTheme::C::paperCard);
    g.setColour (bgCol);
    g.fillRoundedRectangle (bounds, 8.0f);

    // Fine sketch border
    juce::Colour borderCol = isHovered ? moduleColor : PaperTheme::C::inkBorder.withAlpha (0.7f);
    CustomLookAndFeel::drawSketchRect (g, bounds, 8.0f, borderCol, isHovered ? 1.5f : 1.0f);

    float cx = bounds.getCentreX();

    // 1. Subtle Chevron Arrow
    g.setColour (isHovered ? moduleColor : PaperTheme::C::inkBlack);
    juce::Path chevron;
    float arrowY = bounds.getY() + 18.0f;
    float arrowShift = isHovered ? (direction == Left ? -2.0f : 2.0f) : 0.0f;

    if (direction == Left)
    {
        chevron.startNewSubPath (cx + 4.0f + arrowShift, arrowY - 7.0f);
        chevron.lineTo (cx - 4.0f + arrowShift, arrowY);
        chevron.lineTo (cx + 4.0f + arrowShift, arrowY + 7.0f);
    }
    else
    {
        chevron.startNewSubPath (cx - 4.0f + arrowShift, arrowY - 7.0f);
        chevron.lineTo (cx + 4.0f + arrowShift, arrowY);
        chevron.lineTo (cx - 4.0f + arrowShift, arrowY + 7.0f);
    }
    g.strokePath (chevron, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 2. Direction Label (PREV / NEXT)
    g.setColour (PaperTheme::C::inkMuted);
    g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
    juce::Rectangle<float> lblArea (bounds.getX() + 1.0f, arrowY + 9.0f, bounds.getWidth() - 2.0f, 13.0f);
    g.drawText (direction == Left ? "PREV" : "NEXT", lblArea, juce::Justification::centred);

    // 3. Compact Target Module Stamp (Badge number e.g. "01", "02")
    juce::String badge = moduleName.upToFirstOccurrenceOf (" ", false, false);
    if (badge.isEmpty()) badge = juce::String (targetIndex + 1);

    juce::Rectangle<float> badgeArea (cx - 11.0f, lblArea.getBottom() + 4.0f, 22.0f, 16.0f);
    g.setColour (moduleColor.withAlpha (isHovered ? 0.25f : 0.14f));
    g.fillRoundedRectangle (badgeArea, 3.0f);
    CustomLookAndFeel::drawSketchRect (g, badgeArea, 3.0f, moduleColor.withAlpha (0.6f), 1.0f);

    g.setColour (moduleColor);
    g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
    g.drawText (badge, badgeArea, juce::Justification::centred);

    // 4. Jack Port on the facing edge (where the patch cable plugs in)
    float portY = bounds.getY() + bounds.getHeight() * 0.5f;
    if (direction == Left)
    {
        float portX = getLocalBounds().toFloat().getRight() - 1.0f;
        CustomLookAndFeel::drawSketchPort (g, portX, portY, 8.0f, moduleColor);
    }
    else
    {
        float portX = getLocalBounds().toFloat().getX() + 1.0f;
        CustomLookAndFeel::drawSketchPort (g, portX, portY, 8.0f, moduleColor);
    }
}
