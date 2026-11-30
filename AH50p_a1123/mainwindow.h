#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "settingsdialog.h"

#include <QDragEnterEvent>
#include <QDragLeaveEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QEvent>
#include <QIcon>
#include <QImage>
#include <QLabel>
#include <QMainWindow>
#include <QMimeData>
#include <QPixmap>
#include <QPoint>
#include <QPointF>
#include <QRectF>
#include <QResizeEvent>
#include <QSize>
#include <QStack>
#include <QString>
#include <QToolButton>
#include <QVariantAnimation>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief 應用程式主視窗類別
 *
 * 負責統整以下核心功能：
 * 1. 影像檔案開啟（對話框選取／拖曳加入）、儲存與另存新檔
 * 2. Undo / Redo 操作歷史堆疊與還原原始影像
 * 3. 動態最佳顯示比例（100% 永遠完整顯示整張圖片）與滑桿 / Ctrl+滾輪縮放
 * 4. 右側可滑出收合側欄（展開佔畫面 1/5 寬度）
 * 5. 右側側欄導覽縮圖、檢視範圍紅框繪製，以及滑鼠點擊跳轉與拖曳紅框捲動
 * 6. 右上角設定按鈕與繁體中文／英文介面即時切換
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    /**
     * @brief 套用處理後的新影像並更新畫面
     * @param newImage 經過濾鏡或演算法處理後的新 QImage
     */
    void applyProcessedImage(const QImage &newImage);

protected:
    /// 監聽主視窗尺寸改變，使展開中的右側側欄維持佔畫面 1/5 寬度
    void resizeEvent(QResizeEvent *event) override;

    /// 攔截工作區尺寸變動、導覽縮圖互動與 Ctrl + 滑鼠滾輪縮放
    bool eventFilter(QObject *watched, QEvent *event) override;

    // --- 拖曳加入圖片事件 ---
    void dragEnterEvent(QDragEnterEvent *event) override; ///< 偵測拖曳物件進入視窗，若為圖片則啟用醒目提示
    void dragMoveEvent(QDragMoveEvent *event) override;   ///< 維持圖片檔案拖曳期間的接受狀態
    void dragLeaveEvent(QDragLeaveEvent *event) override; ///< 拖曳移出視窗時關閉醒目提示
    void dropEvent(QDropEvent *event) override;           ///< 放開滑鼠時載入拖曳的圖片檔案

private slots:
    // --- 檔案與編輯操作 ---
    void onOpenImage();                  ///< 透過檔案對話框開啟影像
    void onSaveImage();                  ///< 儲存目前影像（若無路徑則轉呼叫另存新檔）
    void onSaveImageAs();                ///< 另存影像至指定路徑與格式
    void onResetImage();                 ///< 還原為最初載入的原始影像與 100% 縮放
    void onUndo();                       ///< 復原上一步影像變更
    void onRedo();                       ///< 重做先前被復原的影像變更

    // --- 檢視與介面控制 ---
    void onZoomSliderChanged(int value); ///< 縮放滑桿數值變動時更新顯示比例
    void onResetZoom();                  ///< 按下「重製縮放比」將縮放重設回 100%
    void onToggleSidebar();              ///< 切換右側側欄展開／收合動畫
    void onOpenSettings();               ///< 開啟設定對話框並在套用後更新語言

private:
    // --- 初始化與介面設定 ---
    void setupConnections();             ///< 建立所有 UI 元件與 Slot 的訊號槽連接
    void setupFallbackIcons();           ///< 若系統缺少主題圖示，補上 Qt 內建標準圖示
    void setupSettingsCornerButton();    ///< 在功能表列最右側建立齒輪設定按鈕並保留右側間距
    void setupDropOverlay();             ///< 建立覆蓋於影像工作區上方的「拖曳加入圖片」醒目遮罩
    void setupSidebarAnimation();        ///< 初始化右側側欄的平滑滑動動畫
    void loadSavedLanguage();            ///< 從 QSettings 讀取上次儲存的介面語言
    void applyLanguage(SettingsDialog::Language language); ///< 即時套用中／英文介面文字並存檔
    void updateWindowTitle();            ///< 依目前檔名與語言更新主視窗標題列
    QIcon createGearIcon() const;        ///< 使用 QPainter 向量繪製備用齒輪圖示
    QString localizedText(const QString &zh, const QString &en) const; ///< 依目前語言回傳對應字串

    // --- 拖曳圖片驗證與共用載入 ---
    QString extractImagePathFromMimeData(const QMimeData *mimeData) const; ///< 檢查拖曳資料是否包含支援的圖片檔案
    void setDropHighlightActive(bool active);                              ///< 開啟／關閉工作區拖曳醒目效果與遮罩
    bool loadImageFromPath(const QString &filePath);                       ///< 共用載入影像函式（開檔與拖曳皆呼叫此處）

    // --- 版面比例與影像顯示計算 ---
    int targetSidebarWidth() const;      ///< 計算側欄展開時應有的寬度（總寬 1/5 扣除按鍵軌寬度）
    double calculateFitScale() const;    ///< 計算完整顯示整張圖片於工作區所需的基準縮放倍率
    bool canScrollWorkspace() const;     ///< 判斷主影像工作區目前是否可捲動（有出現捲軸）
    void resetZoom();                    ///< 將縮放倍率與滑桿數值重設為 100%（不重複觸發重繪）
    void updateImageDisplay(bool smooth = true);          ///< 依目前倍率縮放並顯示圖片於 imageLabel
    void refreshNavigatorSourcePixmap();                  ///< 產生供導覽縮圖使用的快取小圖以提升效能
    void scheduleNavigatorUpdate(bool smooth = true);     ///< 透過事件佇列合併並延遲重繪導覽縮圖
    void updateNavigatorPreview(bool smooth = true);      ///< 繪製右側導覽縮圖與檢視範圍紅色方框
    void updateNavigatorCursor(const QPointF &canvasPos); ///< 依游標位置切換導覽區滑鼠指標樣式
    void updateActionStates();                            ///< 統一控管各按鈕與滑桿的啟用／停用狀態
    bool saveImageToPath(const QString &filePath);        ///< 實際執行 QImage 寫檔與錯誤提示

    // --- UI 與應用程式設定 ---
    Ui::MainWindow *ui;
    QToolButton *m_settingsButton = nullptr; ///< 掛載在功能表列最右側的齒輪設定按鈕
    QLabel *m_dropOverlayLabel = nullptr;    ///< 拖曳圖片時覆蓋在影像工作區的半透明醒目提示層
    SettingsDialog::Language m_currentLanguage = SettingsDialog::Language::TraditionalChinese; ///< 目前介面語言

    // --- 影像資料與操作歷史 ---
    QImage m_originalImage;          ///< 最初載入的原始影像（供 Reset 還原使用）
    QImage m_currentImage;           ///< 目前正在檢視／編輯的影像（存檔對象）
    QPixmap m_currentPixmap;         ///< 目前影像的 QPixmap 快取，避免縮放時反覆由 QImage 轉換
    QPixmap m_navigatorSourcePixmap; ///< 縮小至 512px 以內的導覽縮圖快取，確保拖曳與捲動流暢
    QSize m_displayedImageSize;      ///< 目前顯示在 imageLabel 上、縮放後的實際像素尺寸
    QString m_currentFilePath;       ///< 目前開啟或最後一次儲存的檔案完整路徑
    QStack<QImage> m_undoStack;      ///< 復原（Undo）歷史影像堆疊
    QStack<QImage> m_redoStack;      ///< 重做（Redo）歷史影像堆疊

    // --- 縮放控制 ---
    double m_baseScale = 1.0;        ///< 100% 縮放所對應的「最佳完整顯示比例」基準值
    double m_zoomFactor = 1.0;       ///< 使用者調整的相對倍率（例如 100% = 1.0, 200% = 2.0）

    // --- 右側側欄與重繪排程 ---
    QVariantAnimation *m_sidebarAnimation = nullptr; ///< 控制側欄寬度平滑變化的動畫物件
    bool m_isSidebarOpen = false;                    ///< 紀錄右側側欄目前是否為展開狀態
    bool m_navigatorUpdatePending = false;           ///< 避免同一事件週期重複排程導覽縮圖重繪
    bool m_navigatorSmoothPending = false;           ///< 紀錄待執行重繪是否需啟用平滑濾鏡

    // --- 右側導覽縮圖座標映射與滑鼠拖曳狀態 ---
    QRectF m_navUnionRect;           ///< 圖片與視區在內容座標系中的聯集矩形（供滑鼠反算座標）
    QRectF m_navViewportContentRect; ///< 目前工作區檢視範圍在內容座標系中的矩形
    QRectF m_navMappedViewportRect;  ///< 紅色方框在導覽畫布（canvas）中的矩形位置
    QPointF m_navOrigin;             ///< 聯集矩形映射到導覽畫布上的左上角起始偏移量
    double m_navScale = 0.0;         ///< 內容座標系轉換至導覽畫布的縮放比例

    bool m_isDraggingNavigator = false; ///< 標記使用者目前是否正在拖曳右側導覽紅框
    QPointF m_navDragStartPos;          ///< 開始拖曳時，滑鼠在導覽畫布上的起始位置
    QPoint m_navDragStartScroll;        ///< 開始拖曳時，主工作區水平與垂直捲軸的初始數值
    double m_navDragScale = 0.0;        ///< 開始拖曳當下的映射倍率，確保拖曳位移比例一致
};

#endif // MAINWINDOW_H