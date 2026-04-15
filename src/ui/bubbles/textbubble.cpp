#include "TextBubble.h"
#include <QFontMetricsF>
#include <QDebug>
#include <QFont>
#include "global.h"
#include <QTimer>
#include <QTextDocument>
#include <QTextBlock>
#include <QTextLayout>
#include <QFont>
#include <QLabel>

TextBubble::TextBubble(ChatRole role, const QString &text, QWidget *parent)
    :BubbleFrame(role, parent)
{
    m_pTextEdit = new QTextEdit();
    m_pTextEdit->setReadOnly(true);
    m_pTextEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_pTextEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_pTextEdit->installEventFilter(this);

    m_pTextEdit->setLineWrapMode(QTextEdit::WidgetWidth);
    QTextOption opt = m_pTextEdit->document()->defaultTextOption();
    opt.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    m_pTextEdit->document()->setDefaultTextOption(opt);

    QFont font("Microsoft YaHei");
    font.setPointSize(12);
    m_pTextEdit->setFont(font);
    setPlainText(text);
    setWidget(m_pTextEdit);//调用了基类的函数
    initStyleSheet();
}

bool TextBubble::eventFilter(QObject *o, QEvent *e)
{
    if(m_pTextEdit == o && e->type() == QEvent::Paint)
    {//调整窗口大小时会影响气泡的大小
        adjustTextHeight(); //PaintEvent中设置
    }
    return BubbleFrame::eventFilter(o, e);
}

// void TextBubble::setPlainText(const QString &text)
// {
//     m_pTextEdit->setPlainText(text);
//     // m_pTextEdit->setHtml(text);
//     //找到段落中最大宽度
//     qreal doc_margin = m_pTextEdit->document()->documentMargin();
//     int margin_left = this->layout()->contentsMargins().left();
//     int margin_right = this->layout()->contentsMargins().right();
//     QFontMetricsF fm(m_pTextEdit->font());
//     QTextDocument *doc = m_pTextEdit->document();
//     int max_width = 0;
//     //遍历每一段找到 最宽的那一段
//     for (QTextBlock it = doc->begin(); it != doc->end(); it = it.next())    //字体总长
//     {
//         // int txtW = int(fm.width(it.text()));
//         int txtW = int(fm.horizontalAdvance(it.text()));
//         max_width = max_width < txtW ? txtW : max_width;                 //找到最长的那段
//     }

//     setMaximumWidth(max_width + doc_margin * 2 + (margin_left + margin_right));        //设置最大宽度
// }

// void TextBubble::adjustTextHeight()
// {
//     qreal doc_margin = m_pTextEdit->document()->documentMargin();    //字体到边框的距离默认为4
//     QTextDocument *doc = m_pTextEdit->document();
//     qreal text_height = 0;
//     //把每一段的高度相加=文本高
//     for (QTextBlock it = doc->begin(); it != doc->end(); it = it.next())
//     {
//         QTextLayout *pLayout = it.layout();
//         QRectF text_rect = pLayout->boundingRect();                             //这段的rect
//         text_height += text_rect.height();
//     }
//     int vMargin = this->layout()->contentsMargins().top();
//     //设置这个气泡需要的高度 文本高+文本边距+TextEdit边框到气泡边框的距离
//     setFixedHeight(text_height + doc_margin *2 + vMargin*2 );
// }

void TextBubble::setPlainText(const QString &text)
{
    m_pTextEdit->setPlainText(text);

    // 最大的内容宽度（只针对文本内容，不含左右气泡 margin）
    const int MAX_CONTENT_WIDTH = 360; // 根据UI调整
    const int SAFETY_PADDING = 4;      // 容错像素，避免像素舍入导致换行

    // 文档与布局相关的 margin
    QTextDocument *doc = m_pTextEdit->document();
    qreal doc_margin = doc->documentMargin();
    int margin_left = this->layout()->contentsMargins().left();
    int margin_right = this->layout()->contentsMargins().right();

    // 先让文档在“无限宽”下计算它的理想宽度（不做强制换行）
    doc->setTextWidth(-1);
    qreal idealW = doc->size().width(); // 文本在不换行时的理想宽度

    // 决定实际内容宽度：不超过 MAX_CONTENT_WIDTH（减去 doc_margin）
    qreal contentW = qMin(idealW, (qreal)(MAX_CONTENT_WIDTH - doc_margin * 2));

    // 加一点安全像素，避免由于舍入或样式因素导致多出几像素而被换行
    contentW += SAFETY_PADDING;

    // 告诉文档现在按 contentW 来换行，这样 doc->size() 会反映换行后的尺寸
    doc->setTextWidth(contentW);

    // 根据 contentW 和各种 margin 设置 QTextEdit 的宽度（保证 WidgetWidth 换行生效）
    int totalWidgetW = int(contentW + doc_margin * 2 + margin_left + margin_right);
    m_pTextEdit->setFixedWidth(totalWidgetW);

    // 让气泡的最大宽度/当前宽度与文本编辑器保持一致
    setMaximumWidth(totalWidgetW);

    // 立即调整高度（会使用 doc->size()）
    adjustTextHeight();
}

void TextBubble::adjustTextHeight()
{
    QTextDocument *doc = m_pTextEdit->document();
    qreal doc_margin = doc->documentMargin();

    // 文档当前的 size() 已基于 setTextWidth(contentW) 进行计算，直接取高度
    qreal contentH = doc->size().height();

    // 给 QTextEdit 和 Bubble 设置高
    int textEditH = int(contentH + doc_margin * 2 + 0.5);
    m_pTextEdit->setFixedHeight(textEditH);

    int vMargin = this->layout()->contentsMargins().top();
    int bubbleH = textEditH + vMargin * 2;
    setFixedHeight(bubbleH);
}

void TextBubble::initStyleSheet()
{
    m_pTextEdit->setStyleSheet("QTextEdit{background:transparent;border:none}");
}
