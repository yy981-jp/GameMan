#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include <cstdlib>
#include <QtCore/QString>
#include <QtCore/QFileInfo>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QFileIconProvider>
#include <QtGui/QPixmap>
#include <QtGui/QIcon>
#include <QtGui/QKeyEvent>
#include <QtGui/QScreen>

#include <yy981/fs.h>
#include <yy981/string.h>

constexpr int ISize(128), LSize(10);
namespace fs = std::filesystem;
QGridLayout layout;
int buttons(0);

class CWidget : public QWidget {
protected:
    void keyPressEvent(QKeyEvent* event) override {
        switch (event->key()) {
            case Qt::Key_Escape:
            case Qt::Key_Enter:
            case Qt::Key_Shift:
                QApplication::quit();  // エスケープまたはエンターで終了
        }
    }
};

void createButton(fs::path f) {
		// std::cout << "[" << f.string() << "]\n";
    // アイコン取得
    QFileInfo fileInfo(QString::fromStdString(f.string()));
    QFileIconProvider iconProvider;
    QIcon fileIcon = iconProvider.icon(fileInfo);
    // アイコンをQPixmapに変換
    QPixmap pixmap = fileIcon.pixmap(ISize, ISize);

    QPushButton* current = new QPushButton(QIcon(pixmap), QString::fromStdString(f.stem().string()));
    current->setIconSize(QSize(ISize, ISize));
    current->setFixedSize(ISize * 1.5, ISize);  // ボタンサイズを固定
    current->setStyleSheet("font-size: " + QString::number(ISize / 5) + "px;font:bold");

    // ボタンがクリックされたときにコマンドを実行
    QObject::connect(current, &QPushButton::clicked, [=] {
		std::cout << f.string() << "\n";
        if (fs::is_directory(f)) yfs::start("callAPP.exe",f.string()); else yfs::start(f.string());
		QApplication::quit();
    });

    layout.addWidget(current, buttons % LSize, buttons / LSize); // グリッドレイアウトに追加
    ++buttons;
}

std::vector<std::string> exeExc;

int main(int argc, char* argv[]) {
	if (argc != 2) proc::start("note.exe","callAPP ARG2 3 10000");
	{
		std::ifstream ifs("../ignoreExe.txt");
		std::string str;
		while (std::getline(ifs,str)) {
			exeExc.emplace_back(str);
		}
	}
    QApplication a(argc, argv);

    CWidget* window = new CWidget;
    window->setLayout(&layout);

    // ボタンの作成
	std::cout << "Scanning: " << argv[1] << std::endl;
    for (const fs::directory_entry& e : fs::recursive_directory_iterator(argv[1])) {
		fs::path p = e.path();
		if (p.extension() != ".exe" || is_or(p.stem().string(),exeExc)) continue;
		std::cout << "Found: " << e.path().string() << std::endl;
		createButton(p);
	}

    window->showFullScreen();
    return a.exec();
}
