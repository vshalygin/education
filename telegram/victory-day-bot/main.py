import os
import random
from telegram import Update, InputFile
from telegram.ext import Application, CommandHandler, MessageHandler, filters, ContextTypes

TOKEN = "7754676818:AAEWVgtAb1yU3euISUVLLnKGluVvotLIyyw"
DATA = {
    "Причины" : ("reasons/reasons.txt", "reasons/reasons.jpg"),
    "Блокада Ленинграда" : ("leningrad-siege/leningrad-siege.txt", "leningrad-siege/leningrad-siege.jpg"),
    "Битва за Москву": ("battles/moscow-battle/moscow-battle.txt", "battles/moscow-battle/moscow-battle.webp"),
    "Сталинградская битва" : ("battles/stalingrad-battle/stalingrad-battle.txt", "battles/stalingrad-battle/stalingrad-battle.webp"),
    "Курская битва" : ("battles/kursk-battle/kursk-battle.txt", "battles/kursk-battle/kursk-battle.webp"),
    "Операция Багратион" : ("battles/bagration/bagration.txt", "battles/bagration/bagration.jpg"),
    "Битва за Берлин" : ("battles/berlin-battle/berlin-battle.txt", "battles/berlin-battle/berlin-battle.jpg"),
    "Потери" : ("loss-of-life/loss-of-life.txt", "loss-of-life/loss-of-life.jpg"),
    "Полководцы" : ("generals/generals.txt", "generals/generals.png")
}

async def start(update: Update, context: ContextTypes.DEFAULT_TYPE):
    welcome_text = "Привет! Я рассказываю про Великую Отечественную Войну. Доступные темы для ввода:\n" + "\n".join(DATA.keys())
    await update.message.reply_text(welcome_text)

async def handle_message(update: Update, context: ContextTypes.DEFAULT_TYPE):
    user_input = update.message.text

    if user_input in DATA:
        descr_file_path, image_path = DATA[user_input]
        descr_file = open(descr_file_path, "r", encoding="utf-8")
        descr = descr_file.read()
        descr_file.close()

        descr = descr[:1024]

        with open(image_path, 'rb') as photo:
            await update.message.reply_photo(
                photo=InputFile(photo),
                caption=descr
            )
    else:
        await update.message.reply_text("Тема не найдена. Доступные темы:\n" + "\n".join(DATA.keys()))

def main():
    app = Application.builder().token(TOKEN).build()
    
    app.add_handler(CommandHandler("start", start))
    app.add_handler(MessageHandler(filters.TEXT & ~filters.COMMAND, handle_message))
    
    print("Бот запущен...")
    app.run_polling()

if __name__ == "__main__":
    main()
