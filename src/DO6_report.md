# Basic CI/CD

## Contents


1. [Chapter I](#chapter-1) \
  1.1. [Настройка gitlab-runner](#настройка-gitlab-runner)  \
  1.2. [Сборка](#сборка)  \
  1.3. [Тест кодстайла](#тест-кодстайла)   \
  1.4. [Интеграционные тесты](#интеграционные-тесты)  \
  1.5. [Этап деплоя](#этап-деплоя)  \
  1.6. [Дополнительно. Уведомления](#дополнительно-уведомления)



## Chapter I



### Настройка **gitlab-runner**



##### Подними виртуальную машину *Ubuntu Server 22.04 LTS*.

![виртуальная_машина_1](images/vm_1.png)
> Виртуальнуя машина *Ubuntu Server 22.04 LTS*.

##### Скачай и установи на виртуальную машину **gitlab-runner**.

![down_git_run](images/down_git_run.png)
> загрузка **gitlab-runner**

![install_git_run](images/install_git_run.png)
> установка **gitlab-runner**

##### Запусти **gitlab-runner** и зарегистрируй его для использования в текущем проекте (*DO6_CICD*).

![reg_git_run](images/reg_git_run_1.png)
> регистрация **gitlab-runner**


![build_git_run_1](images/reg_git_run_2.png)
> регистрация **gitlab-runner**

![build_git_run_2](images/reg_git_run_3.png)
> регистрация **gitlab-runner**




### Сборка

Написать этап для CI по сборке приложений из проекта C2_SimpleBashUtils:
В файле .gitlab-ci.yml добавить этап запуска сборки через мейк файл из проекта C2
Файлы, полученные после сборки (артефакты), сохранять в произвольную директорию со сроком хранения 30 дней.


![build_yml](images//build_yml.png)
> конфигурационный файл


![build_gitlab](images//build_gitlab.png)
> сборка проекта


### Тест кодстайла



#### Напиши этап для **CI**, который запускает скрипт кодстайла (*clang-format*).

![style_yml](images//style_yml.png)
> конфигурационный файл кодстайла


![style_git](images//style_git.png)
> Тест кодстайла


### Интеграционные тесты

![test_yml](images//test_yml.png)
> конфигурационный файл кодстайла


![test_gitlab](images//test_gitlab.png)
> Тест кодстайла

### Этап деплоя


##### Подними вторую виртуальную машину *Ubuntu Server 22.04 LTS*.

![vm_2](images/vm_2.png)
> Тест кодстайла

![vm_net](images/vm_net.png)
> Сеть из виртуальных машин

#### Напиши этап для **CD**, который «разворачивает» проект на другой виртуальной машине.

##### Запусти этот этап вручную при условии, что все предыдущие этапы прошли успешно.

![run_deploy](images/run_deploy.png)
> запуск этопа deploy

##### Напиши bash-скрипт, который при помощи **ssh** и **scp** копирует файлы, полученные после сборки (артефакты), в директорию */usr/local/bin* второй виртуальной машины.

![deploy_skript](images/deploy_skript.png)
> deploy скрипт

##### В файле _gitlab-ci.yml_ добавь этап запуска написанного скрипта.

![run_skript](images/run_skript.png)
> Запуск скрипта


### Дополнительно. Уведомления

#### Настрой уведомления об успешном/неуспешном выполнении пайплайна через бота с именем «[твой nickname] DO6 CI/CD» в *Telegram*.

![telegram_skript](images/telegram_skript.png)
> Телеграм скрипт

![telegram_yml](images/telegram_yml.png)
> Добавление after_script к каждому этапу



![telegram_res_1](images/telegram_res_1.png)
![telegram_res_2](images/telegram_res_2.png)
> Результат работы телеграм-скрипта

