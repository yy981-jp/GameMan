#define UNICODE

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

#include <yy981/proc.h>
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

void createButton(fs::path f, const std::string& label) {
	// アイコン取得
	QFileInfo fileInfo(QString::fromStdString(f.string()));
	QFileIconProvider iconProvider;
	QIcon fileIcon = iconProvider.icon(fileInfo);
	// アイコンをQPixmapに変換
	QPixmap pixmap = fileIcon.pixmap(ISize, ISize);

	QPushButton* current = new QPushButton(QIcon(pixmap), QString::fromStdString(label);
	current->setIconSize(QSize(ISize, ISize));
	current->setFixedSize(ISize * 1.5, ISize);  // ボタンサイズを固定
	current->setStyleSheet("font-size: " + QString::number(ISize / 5) + "px;font:bold");

	// ボタンがクリックされたときにコマンドを実行
	QObject::connect(current, &QPushButton::clicked, [=] {
		proc::start(f.string(),"",false,f.parent_path().string());
		QApplication::quit();
	});

	layout.addWidget(current, buttons % LSize, buttons / LSize); // グリッドレイアウトに追加
	++buttons;
}

std::vector<std::string> exeExc;

int main(int argc, char* argv[]) {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	QApplication a(argc, argv);

	CWidget* window = new CWidget;
	window->setLayout(&layout);

	proc(); // Core
	
	window->showFullScreen();
	return a.exec();
}
