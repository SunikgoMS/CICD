#!/bin/bash

TELEGRAM_BOT_TOKEN="7503043460:AAFsQT4FwoNF8gHXF5s7jeLS2oBj4tbJ4xA"
TELEGRAM_CHAT_ID="5553551054"

if [ -z "${TELEGRAM_BOT_TOKEN}" ] || [ -z "${TELEGRAM_CHAT_ID}" ]; then
  echo "Ошибка: Переменные TELEGRAM_BOT_TOKEN или TELEGRAM_CHAT_ID не установлены."
  exit 1
fi

if [[ "$CI_JOB_STATUS" == "success" ]]; then
  MESSAGE_TEXT="*Уведомление об успешности выполнении пайплайна* 
  
*Проект*: ${CI_PROJECT_NAME}
*Этап*: ${CI_JOB_NAME}
*Ветка*: \`${CI_COMMIT_REF_NAME}\`
*Статус:* ✅ Успешно
[Подробности этапа](${CI_PIPELINE_URL})" 
else
  MESSAGE_TEXT="*Уведомление об успешности выполнении пайплайна*

*Проект*: ${CI_PROJECT_NAME}
*Этап*: ${CI_JOB_NAME}
*Ветка*: \`${CI_COMMIT_REF_NAME}\`
*Статус:* ❌ Завершился с ошибкой
[Подробности этапа](${CI_PIPELINE_URL})" 
fi

curl -s -X POST "https://api.telegram.org/bot${TELEGRAM_BOT_TOKEN}/sendMessage" \
  -d "chat_id=${TELEGRAM_CHAT_ID}" \
  -d "parse_mode=Markdown" \
  -d "text=${MESSAGE_TEXT}"

echo "Уведомление отправлено в Telegram."
