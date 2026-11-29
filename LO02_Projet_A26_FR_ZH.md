# LO02 - Printemps A026 - Projet Codex Naturalis

**LO02 — A026 春季学期 — Codex Naturalis 项目**

Dans ce projet, il s'agit de concevoir et développer une application permettant de jouer au jeu de société *Codex Naturalis* créé par Thomas Dupont, illustré par Maxime Morin, et édité par Bombyx.

本项目要求设计并开发一个应用程序，让用户能够游玩桌游《Codex Naturalis》。该游戏由 Thomas Dupont 设计，Maxime Morin 绘制插图，Bombyx 出版。

Dans ce jeu de pose de cartes, les joueurs s'affrontent en posant les pages du *Codex Naturalis*, le manuscrit secret qui recense les espèces des quatre règnes vivant dans les forêts primaires. Les joueurs placent leurs cartes en fonction des ressources qu'elles rapportent pour remplir des objectifs et élaborer le plus riche des manuscrits.

在这款卡牌摆放游戏中，玩家通过摆放《Codex Naturalis》的书页展开竞争。这部秘密手稿记录了原始森林中分属四个生物界的物种。玩家根据卡牌能带来的资源摆放卡牌，以完成目标并编成内容最丰富的手稿。

Ce jeu se joue de 2 à 4 joueurs mais propose un mode solo dans lequel on peut affronter le moine enlumineur Tybor Kwelein qui peut être vu comme une sorte d'IA remplaçant un deuxième joueur.

这款游戏可由 2 至 4 人游玩，也提供单人模式。在单人模式中，玩家可以与负责为手稿绘制彩饰的修士 Tybor Kwelein 对战。可以把这名修士看作代替第二位玩家的 AI。

Pour découvrir ce jeu, vous pouvez consulter les règles multijoueurs ou en solo en ligne. Il est conseillé de jouer quelques parties pour bien comprendre les différents mécanismes du jeu. Vous pouvez apprendre en jouant en ligne ou regarder les nombreux tutoriels vidéos sur ce jeu.

初次接触这款游戏时，可以在线查阅多人模式或单人模式的规则。建议先玩几局，充分理解游戏的各项机制。你们可以通过在线游玩来学习，也可以观看这款游戏的各类视频教程。

## 1. Fonctionnalités attendues

**1. 功能要求**

L'application devra permettre de jouer des parties de 1 à 4 joueurs en utilisant éventuellement les cartes esprits.

应用程序须支持 1 至 4 名玩家进行游戏，灵魂卡（cartes esprits）可选用。

## 2. Éléments d'interface

**2. 界面要求**

Lors de son ouverture, l'application doit permettre de paramétrer une partie : nombre et nom(s) du ou des joueurs.

启动应用程序时，应当能够设置一局游戏的玩家人数及各玩家的姓名。

L'application doit permettre de jouer la partie en fonction du mode (solo ou multijoueurs), de vérifier la validité des actions des joueurs (placement des jetons, choix d'une carte animal, placement d'un animal), de déterminer la fin de la partie, de compter les points et de déterminer le gagnant.

应用程序须支持按所选模式（单人或多人）进行游戏，检查玩家操作是否合法（放置标记物、选择动物卡、放置动物），判断游戏是否结束，统计分数并确定获胜者。

Il doit être possible de jouer soit en mode console. Vous êtes libre d'organiser votre interface du moment qu'elle permet de piloter facilement l'application. Les visuels doivent être suffisants pour comprendre l'état du jeu.

游戏须支持在控制台模式下游玩。界面的组织方式可以自行决定，只要操作方便即可。界面显示的信息须足以让玩家理解当前的游戏状态。

## 3. Evolution de l'application

**3. 应用程序的可扩展性**

L'architecture de votre application devra permettre d'intégrer de nouveaux composants. Les choix de conception devront donc permettre de rendre l'application évolutive sans impacter le reste du programme. Ils devront notamment garantir la facilité d'ajout de nouveaux composants en vous inspirant par exemple de l'article de ludikbazar qui explique ce que pourrait être une future extension du jeu.

应用程序的架构须能够集成新的组件。因此，设计时应确保扩展应用程序不会影响程序的其他部分，尤其要让添加新组件变得容易。你们可以参考 ludikbazar 上讨论该游戏未来可能推出何种扩展的文章。

Vous démontrerez la pertinence de votre architecture dans votre rapport en expliquant comment ajouter ces éléments (classes à créer, intégration dans l'architecture, éventuelles modifications de code, ...).

你们需要在报告中说明如何加入这些元素，以论证架构的合理性。说明应涵盖要创建的类、如何将它们集成到现有架构中，以及可能需要修改哪些代码等。

## 4. Consignes

**4. 项目规定**

- Le projet est à effectuer en groupe de 4 ou 5 étudiants;

  项目由 4 或 5 名学生组成小组完成。

- vous êtes libres de réutiliser et modifier du code déjà élaboré en TD pour l'adapter à votre architecture;

  可以复用并修改在习题课（TD）中已经编写的代码，使其适配你们的架构。

- en plus des instructions standards du C++/C++11/C++14/C++17/C++20, vous pouvez utiliser l'ensemble des bibliothèques standards du C++11/C++14/C++17/C++20/C++24 ;

  除了 C++、C++11、C++14、C++17 和 C++20 的标准语言指令，你们还可以使用 C++11、C++14、C++17、C++20 和 C++24 的全部标准库。

## 5. Livrable attendu

**5. 交付要求**

Pour mener ce projet, vous devrez vous organiser de manière efficace. Il sera donc important de tenter de réfléchir aux tâches que vous allez devoir réaliser en vous posant pour chacune d'elles les questions suivantes :

为了完成项目，小组需要高效地组织工作。规划时，请针对每项待完成的任务考虑以下问题。

- Cette tâche peut-elle être encore découpée en sous-tâches?

  这项任务还能进一步拆分成子任务吗？

- Quelle est la complexité de la tâche?

  这项任务的复杂程度如何？

- Quelle est la durée estimée pour réaliser cette tâche?

  预计完成这项任务需要多长时间？

- Quelles sont les relations de dépendance entre cette tâche et les autres?

  这项任务与其他任务之间有哪些依赖关系？

Vous devrez ensuite prioriser vos tâches (indispensable, importante, utile, bonus), les répartir entre les différents membres du groupe de projet et construire des rétros-plannings de manière à organiser votre projet en fonction des livrables attendus.

接下来，需要为任务划分优先级（必做、重要、有用、额外），将任务分配给组员，并根据交付要求从截止日期倒推，制订项目进度计划。

Le livrable final est composé des éléments suivants :

最终须提交以下材料。

- **le code source**, i.e. l'ensemble du code source du projet. Attention, ne pas fournir d'exécutable ou de fichier objet ;

  **源代码**。提交项目的全部源代码。请勿提交可执行文件或目标文件。

- **une vidéo de présentation avec commentaires audio**, i.e. une video de présentation dans laquelle vous filmerez et commenterez votre application afin de démontrer le bon fonctionnement de chaque fonctionnalité attendue (max 10 min, 99 Mo);

  **带语音讲解的展示视频**。录制应用程序的使用过程并配上讲解，展示每项要求的功能均能正常运行。视频最长 10 分钟，文件大小上限为 99 MB。

- **un rapport en format .pdf (de 20 à 25 pages)** composé des parties suivantes :

  **一份 PDF 报告（20 至 25 页）**，包含以下内容。

  - une synthèse de ce que permet votre application (en précisant parmi les opérations attendues celles qui ont été implémentées et celles qui ne l'ont pas été);

    概述应用程序能够实现哪些功能，并明确指出要求中的哪些操作已经实现、哪些尚未实现。

  - la description précise de votre architecture en justifiant vos choix;

    准确描述应用程序的架构，并说明各项设计选择的理由。

  - une argumentation détaillée où vous montrerez que votre architecture permet facilement des évolutions (voir explications ci-dessus). Il est attendu de présenter des diagrammes UML qui illustrent correctement (et au bon niveau de détails) les sous-parties que vous décrivez;

    详细论证你们的架构为何易于扩展（见上文说明）。须提供 UML 图，以恰当的详细程度准确呈现所描述的各个子部分。

  - une description détaillée du planning effectif de votre projet;

    详细说明项目实际执行的进度安排。

  - une description détaillée de la contribution personnelle de chacun des membres du groupe sur les différents livrables (cette partie sera notamment utilisée pour la notation). Vous évaluerez en % la part de contribution de chaque membre sur l'ensemble du projet. Chaque membre devra aussi reporter une évaluation du nombre d'heures de travail qu'il a consacré au projet.

    详细说明每位组员对各项交付材料的个人贡献，这一部分将作为评分依据。需要用百分比估算各组员对整个项目的贡献比例。每位组员还须填写自己为该项目投入的估计工时。

  Pour ce rapport, vous pouvez réutiliser sans limite les parties pertinentes qui ont déjà été rédigées dans les compte-rendus pour les compléter.

  撰写报告时，可以不限篇幅地复用已写在阶段报告中的相关内容，并在此基础上补充完善。

**L'ensemble des livrables est à rendre avant le 28 décembre 23h59 au plus tard (partout dans le monde).**

**所有交付材料最迟须于 12 月 28 日 23:59 前提交（Anywhere on Earth，AoE）。**

## 6. Évaluation

**6. 评分标准**

Barême de l'évaluation du projet sur 20 :

项目满分为 20 分。

- couverture des fonctionnalités demandées : 10 points;

  要求功能的实现情况，10 分。

- choix de conception et architecture : 5 points; en particulier sera évaluée la capacité de l'architecture à s'adapter aux changements (extensions, nouvelles IA);

  设计选择与架构，5 分。重点考查架构适应变化的能力，例如新增扩展或引入新的 AI。

- évaluation des livrables : 5 points (vidéo, code source, rapport, compte rendus intermédiaires, respect des consignes).

  交付材料，5 分。考查展示视频、源代码、报告、阶段报告以及对项目规定的遵守情况。

## 7. Conseils

**7. 项目建议**

Vous devriez commencer à sérieusement réfléchir au projet dès le début du semestre, les premiers jours servant à découvrir le jeu et apprendre à jouer.

建议从学期初就开始认真思考项目，最初几天可以用来了解这款游戏并学会怎么玩。

Le temps de travail attendu est de l'ordre de 4 à 5h de travail en moyenne par semaine et par membre sur chacune des 8-10 semaines actives du projet. Il est donc important d'avancer régulièrement et de ne surtout pas attendre les 2-3 dernières semaines.

项目实际开展的 8 至 10 周内，预计每位组员平均每周投入约 4 至 5 小时。因此，应持续推进，千万别等到最后 2 至 3 周才开始。

Il est fortement recommandé d'utiliser un logiciel de gestion de versions afin de faciliter le travail collaboratif.

强烈建议使用版本控制软件，方便小组协作。

Plusieurs TDs utilisent certains concepts plus ou moins communs au projet afin de commencer à vous familiariser avec les différentes entités de l'application qui est à développer. On ne perdra pas de vue que les questions développées dans ces TDs ne constituent pas une architecture forcément pertinente pour le projet.

有几次习题课（TD）会用到一些与项目相关的概念，帮助你们初步熟悉待开发应用中的各类实体。请记住，习题课中讨论的方法未必能组成适合本项目的架构。

La partie difficile du projet est la conception de votre architecture : c'est là-dessus qu'il faut concentrer vos efforts et passer le plus de temps au départ. Une des difficultés est l'acquisition des concepts orientés objets au fur et à mesure du semestre qui remettra certainement en cause votre architecture. C'est normal.

项目的难点在于架构设计。项目初期应把主要精力和时间花在这里。随着学期推进，你们会逐步学到新的面向对象概念，很可能因此重新审视甚至调整已有架构。这是正常的。

Il est conseillé d'étudier au moins les *design patterns* suivants qui pourraient être utiles pour élaborer l'architecture de votre projet : decorator, factory, abstract factory, builder, bridge, composite, iterator, template method, adapter, visitor, strategy, facade, memento. En plus de vous donner des idées de conception, cette étude vous permettra de vous approprier les principaux modèles de conception. Attention, cela ne signifie pas qu'ils doivent forcément tous être utilisés.

建议至少了解以下可能用于项目架构的设计模式：装饰器（Decorator）、工厂（Factory）、抽象工厂（Abstract Factory）、建造者（Builder）、桥接（Bridge）、组合（Composite）、迭代器（Iterator）、模板方法（Template Method）、适配器（Adapter）、访问者（Visitor）、策略（Strategy）、外观（Facade）和备忘录（Memento）。学习这些模式可以提供设计思路，也有助于掌握常见的设计模式。实际使用时，按项目需要选用即可。

L'apparence de l'application ne sera pas prise en compte dans la notation. Soyez avant tout fonctionnels. Cela peut être très moche du moment que c'est jouable. En particulier le design des différents éléments visuels n'ont pas à être esthétiques : il faut simplement que l'on puisse jouer.

应用程序的外观不计入评分。优先确保功能可用。界面即使很粗糙也没关系，只要能够游玩。各个视觉元素也无须追求美观，以能支持正常游玩为准。
