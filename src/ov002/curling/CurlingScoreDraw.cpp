#pragma thumb on
#include "ov002/curling/CurlingScoreDraw.hpp"
#include "ov002/curling/CurlingCourseState.hpp"

static int s_numberWidth[10] = { 22, 11, 16, 14, 15, 14, 18, 17, 17, 18 };

namespace curling {

CurlingScoreDraw::CurlingScoreDraw()
{
}

CurlingScoreDraw::~CurlingScoreDraw()
{
}

CurlingScoreDraw* CurlingScoreDraw::getSingleton()
{
    static CurlingScoreDraw m_singleton;
    return &m_singleton;
}

void CurlingScoreDraw::setup()
{
    data_.setup("data/minigame/curling/number.tex", 0, 0);
    texture_ = (TextureObject*)data_.getAddr();
    texture_->loadToVram(1);
    for (int i = 0; i < DIGIT_MAX; i++) {
        digits_[i].texture_ = texture_;
        digits_[i].screens_ = 1;
        digits_[i].setPolygonID(1);
        digits_[i].setAlpha(0x1f);
        digits_[i].enable_ = 0;
    }
    numberU_[1] = 0;
    for (int i = 2; i < 10; i++) {
        numberU_[i] = numberU_[i - 1] + (s_numberWidth[i - 1] + 3);
    }
    numberU_[0] = numberU_[9] + (s_numberWidth[9] + 3);
    blink_ = 0;
    blinkCount_ = 0;
}

void CurlingScoreDraw::cleanup()
{
    texture_->freeVram();
    data_.cleanup();
    texture_ = 0;
}

void CurlingScoreDraw::draw()
{
    updateScoreImage();
    setupOrtho2DFine();
    for (int i = 0; i < DIGIT_MAX; i++) {
        digits_[i].draw();
    }
}

void CurlingScoreDraw::setBlinkState(bool blink)
{
    blink_ = blink;
    if (blink_) {
        blinkCount_ = 0;
        return;
    }
    for (int i = 0; i < DIGIT_MAX; i++) {
        digits_[i].setAlpha(0x1f);
    }
}

void CurlingScoreDraw::updateScoreImage()
{
    if (blink_) {
        blinkCount_++;
        if (blinkCount_ >= 0 && blinkCount_ < 0x1e) {
            for (int i = 0; i < DIGIT_MAX; i++) {
                digits_[i].setAlpha(0x1f);
            }
        } else if (blinkCount_ >= 0x1e && blinkCount_ < 0x23) {
            for (int i = 0; i < DIGIT_MAX; i++) {
                digits_[i].setAlpha(0);
            }
        } else {
            blinkCount_ = 0;
        }
    }
    int score = data_ov002_021392c8.score_;
    for (int i = DIGIT_MAX - 1; i >= 0; i--) {
        int div = 1;
        for (int j = 0; j < i; j++) {
            div *= 10;
        }
        int number = score / div;
        digits_[i].setSize(s_numberWidth[number] / 2, 0xe);
        digits_[i].setTexCoord(numberU_[number], 0, numberU_[number] + s_numberWidth[number], 0x15);
        int x = 0xf4;
        for (int j = 0; j <= i; j++) {
            x -= 0x16;
        }
        x += (0x16 - s_numberWidth[number]) / 2;
        digits_[i].setPosition(x / 2, 4);
        if (data_ov002_021392c8.score_ >= div) {
            digits_[i].enable_ = 1;
        } else if (div == 1) {
            digits_[i].enable_ = 1;
        } else {
            digits_[i].enable_ = 0;
        }
        score = score % div;
    }
}

}
