#pragma once

#include <QUuid>
#include <QTextEdit>

struct QUuidHash
{
    std::size_t operator()(const QUuid& id) const
    {
        return qHash(id);
    }
};

//temp will be replaced with a full text editor
namespace Canis
{
	namespace Notes
	{
		class CustomTextEdit : public QTextEdit
		{
		public:
			CustomTextEdit(QUuid uuid, QWidget* parent = nullptr);
			virtual ~CustomTextEdit() = default;

			QUuid uuid() const;

		private:
			QUuid m_Uuid;
		};
	}
}