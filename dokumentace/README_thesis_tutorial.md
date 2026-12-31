# Content
1. [How to write a good report, thesis or a paper](#how-to-write-a-good-report-thesis-or-a-paper)
2. [How to create a good presentation for your thesis/paper](#how-to-create-a-good-presentation-for-your-thesispaper)
3. [Dissemination](#dissemination)
4. [What is contribution](#what-is-contribution)
5. [How to read papers](#how-to-read-papers)
6. [How research financing works](#how-research-financing-works)

# How to write a good report, thesis or a paper

## Searching for references/papers to cite

I suggest **[google scholar](https://scholar.google.com/) or [IEEE Xplore](https://ieeexplore.ieee.org/Xplore/home.jsp)**. Scholar has usually also a link to pdf of a paper and also can generate bibtex reference for you. In IEEE Xplore you can log in using SSO and your CTU account. For storing/categorizing papers and reading/annotating them on tablets I suggest using **Zotero**, which has both Linux and IOS/Android app with synchronization. Make sure to **read related works section of the most similar papers** to get additional related references not found by your search!

## Writing environment and Grammar tools

I suggest using [Overleaf](https://www.overleaf.com/) to write latex version of your thesis, report or paper. Use [grammarly](https://app.grammarly.com/) for checking your grammar, which can be done inside the overleaf if you have chrome grammarly plugin installed. For references use bibtex (bib file) that you include in latex. You can also use the MRS thesis template from [here](https://github.com/ctu-mrs/thesis_template).

## AI tools rules

Follow the rules given in here - https://intranet.fel.cvut.cz/cz/rozvoj/MP-pouzivani-ui.pdf - basic rule is not to use AI to generate new text but reformulation of your text is OK. Always make sure to read and fix such a text, dont trust it at all.

# Writing advices

## Motivation and process of writing

**Start writing by not writing full text**. Instead try initially to create only a **white paper** with created section structure and in each section a list of bullet points that describe what you want to include in such a section (bullet points are not necessary for abstract and conclusion). Start from the easiest part for you, not from the start! Typically a paper/thesis/report has following parts: Abstract, Introduction, Related work, Problem definition (optionally if suitable), Methodology (description of your method), Results (showcase of how your method is good, how it compares to other works, how it e.g. scales, how does it work on real robot), Conclusion. I suggest following: start writing from the methodology and results sections, write the abstract and conclusion as the last, and write introduction as the second last before the abstract. Once you have the white paper you can expand the bullet points to full sentences and then connect the individual sentences together to a coherent text.

## Paper (Thesis) Content

**A paper (not only the paper) has four parts: 1. Title, 2. Abstract, 3. Introduction, 4. Rest of the paper. Spend equal time on all four of these!**

**The title should capture what is special about the paper.** From the title you should have a guess of the content of the paper, and recalling the title should help recall the paper. If every other paper in the field could use the same title, it is a bad title. Spend some time inventing terms - memorable and specific are best.

**The introduction section is the most important section of a paper.** Usually once reviewer have finished reading the introduction, he/she has formed an opinion of whether to accept or reject the paper. In the intro you have to sell all the strong parts and all the contributions of your paper, even the achieved results!. If the introduction is strong enough the paper is hard to reject unless you do not deliver what you promissed or you do a really bad job later in the paper. Multiple styles of intro possible: 1. Historical style 2. What did you do (Fig. 1), How did you do it? (Fig. 2).

**The introduction should contain:**

1. What is the problem?
2. Why is it important?
3. Why is the problem hard? What makes it challenging?
4. How far has existing work come? What is the frontier?
5. Why hasn’t the problem been solved? What is the stumbling block?
6. What does our paper contribute? what is the method we propose?
7. What is the key idea? What is the magic trick? What is the new insight or technique that enables us to advance the frontier?
8. What do the experiments say?

Easiest way to write the intro is to answer all these questions first and then expand the answers into paragraphs in this order: one joint paragraph about 1. and 2., one joint paragraph about 3. and  5. and 4., one joint paragraph about 6. and 7., one paragraph about 8.

**Always have some introduction figure that captures the most important parts of the work.** It is important to give the reader some visualization of you are doing such that he/she can use it during reading.

**The less text you need to describe your work the better.** This holds especially for thesis where is usually no hard limit on length and students has feeling that they have to generate as much text as possible, **that is wrong**. Try to use simple English language mostly in present tense and without long convoluted sentences. A good style is to switch between long and short sentences. This is well observable if you keep one sentence per one latex line.

**Try to show as much figures/graphs/visualizations as possible**. Usually a good figure gives more information than a paragraph of text.

**As a reviewer, I often start with a first quick scan to make sure that the document under review is a coherent story. I read the first sentence of each paragraph and try to make sense of the whole text. In well-written documents, this should be the case.** Do not start paragraphs and especially the sections' first paragraph with some BS, first sentence is the most important and should capture what is inside the text below.

## Typical mistakes to avoid

- Do not use future tense when refering to something that is in the thesis/paper later, almost exclusively use present tense.... 
- Do not start sentences with equations or variables.
- Equations are part of sentences so there should be commas or dots after them.
- All figure labels/titles/numbers should be large enough to be read when printed, i.e. almost the same size as other text in the paper/thesis.
- All figures and tables needs to be referenced in the text.
- All Figure and Table captions should be self-contained but not too large, while the table/figure content should be explained in the regular text.
- Citations are part of sentece, so before dot if in the end.
- Do not start sentence with citation.
- Do not try to write "misteriously" that e.g. something is challenging about a problem you are solving, rather make it clear why e.g. something is challenging and do not hesitate to give e.g. examples of challenging situation.
- Do not expect the reader to understand what you are doing and rather expect the reader to have knowledge of any random colegue of yours.
- References to equations should be using \eqref command such that the number is in brackets, e.g. (3.1).
- References to e.g. section or figures should have capital letter, e.g. "see in Fig. 3", "as described in Section 5". You can use both shortened and full words, e.g. "Fig. 3", "Figure 3",  "Sec. 3", "Section 3"

## Related work

Related work is an important part of every research paper and bachelor/master thesis. **It should cover the most important papers relevant to the topic and give the reader the context of the field and of your contribution**. 

It is possible to start the related work with the most fundamental (i.e., usually the oldest) papers, go through their successors and finish with the newest contribution to the field (**history-based**). Another approach is to start with the more general papers and finish with the papers that are the most relevant to the thesis/paper contribution(**dive-into-it-based**). **It is necessary to emphasize the main differences between the proposed (i.e., your) approach and other papers**, do not only describe the state of the field but how it relates to your contributions.

Each referenced paper should be described by at least few sentences, it should highlight the main contribution/idea of that paper. It is possible to be critical, e.g. describe limits of other papers, their weak points, wrong/naive assumptions, etc.
The more the paper is important for your contribution, the more space you should devote to it (even few paragraphs).

**Easy approach to create comprehensive related works section** is TODO

### Good example:
This paper deals with the XY task that was first proposed for mobile robots [1] and later extended to robots with many degrees of freedom [2]. The XY task is NP-complete [3]. Early approaches solve the problem in the discretized space. For example, authors of [4] work with 2D occupancy grid, 3D grids were used [5]. In the paper [6], authors solved the problem by searching hexagonal grids.
The methods [4,5,6] first obtain a graph representation from the considered dicrete space, and then search it using Dijkstra algorithm. A stochastic solution was proposed in [7], where authors generated random number in the space. The paper [7] however assumes that the space contains only real numbers, which practically limits it for xyz. Another disadvantage of [7] is that the random generator is too slow.

### Bad example:
- This paper deals with XY task that has been discussed in many papers [1,2,3,4,5,6,7].  (avoid listing of many references in one sentence, unless they have been described in the previous text)
- It is a hot field in research, there are thousands of solutions [1] (avoid saying 'many papers' if you cite only a few of them)
- A recent apprroach is [Cimrman1891], where .. (avoid saying 'recent' if the paper is too old)


### Be objective - do not positively or negatively judge others' work
- The paper [1] proposes a nice and clever solution ...
- A wonderfull algorithm was presented in [2]...
- The paper [3] proposes a foolish solution to the problem ...

### What to reference/cite:
Everything that was not done by you, or it is not part of your publication, should be cited
- Cite others' papers if you talk about them, use them, improve their solutions, etc.
- Cite you old works if you use them in the current publication.
- Cite images that were not created by you (put 'Image courtesy of [1]' to the image's label)
- References should be even in you source code if it's based on others work (e.g. if you rewrite/use an algorithm from Internet, it is a good practice to put comment to the code with the link to the original source).
- add reference to any "strong claims", e.g. if you say "drones can be used for exploring extraterrestrial life" you should cite where did you get such and information.


## Methodology section
Writing methodology section could be hard as it is one of the sections that requires quite some creativity to make it nice and digestable by the reader. Ideally first prepare a list of topics you need to describe/discuss about your method before you start writing. Follow these requirements when preparing them:
- When desribing you method the most important rule is that you should make it such that your work is reproducible, i.e. anyone who reads the paper should be able (also using e.g. cited works) to reproduce it. 
- It is not always possible to write all details, but you should never conceal something that is crucial for the method to work (e.g. to hide usage of external libraries or to protect your IP). 
- Your method should be described such that the description is selfcontained, i.e. if there are important parts of the method based on others' work, it it usually better to have them written in the paper (you have to also citing the original) instead of only referencing the original. This does not apply if it is something very well know to the comunity. 
- The methodology text should primarly look at your method through glasses of what is novel, what contributes beyond SOTA, what made it work better.... I.e. even in the methodology section you should sell how your method contribute to the comunity (e.g. not a good idea to describe something that the community knows very well).
- From the beggining think what parts of the methods would be nice to visualize graphically and what parts as e.g. pseudocode, try not to have too many of either but at least one of each. Graphicall illustrations are the easiest to digest, so use them.

## Results section
A good style of results section is to:
1. **Introduce an overview od all the experiments** that you will show with small explanation why you show those.
2. Say what are the **parameters of the experiments**, e.g. what drone you used, what processor with GHz you used, what are the params of you alg. in the experiments
3. Repeat until you finish the experiments:
   - introduce a particular experiment and say why you did it and what you want to show with it
   - show the table or the figure/graph of the experiment results
   - discuss the result, what the reader can see in the figure/table, if they show what you wanted to show, also e.g. what are particularly interesting data, etc.
4. A good results section have some **ablation study, some comparison with SOTA and some real experiment**. Put the best results as last and ideally the real experiment as last.

## Example works

### Bachelor/Diploma thesis
Old Diploma theses of CTU can be found at https://dspace.cvut.cz/ 

Example theses are:

Tom Jankovec Bachelor thesis -  https://dspace.cvut.cz/bitstream/handle/10467/64656/F3-BP-2016-Jankovec-Tom-Thesis.pdf

Michal Minarik Bachelor thesis - https://dspace.cvut.cz/bitstream/handle/10467/94707/F3-BP-2021-Minarik-Michal-Improving%20Sampling-Based%20Motion%20Planning%20Using%20Library%20of%20Trajectories.pdf?sequence=-1&isAllowed=y

# How to create a good presentation for your thesis/paper

- Great presentation flow is to create a wow effect in the beginning (using e.g. some cool video) in order to both draw attention and to have the audience something to visualize the problem with during the rest of the presentation, then you can have normal content, and then have wow effect in the end again even e.g. using the same video.
- Do not have content slide unless it is super large presentation, it is a waste of time.
- Have pictures/illustrations/videos in all slides, try to explain complicated math/systems/problems on illustration pictures.
- Make sure to always have a slide where you explain what problem are you trying to solve and why is it challenging.
- Always have a slide about motivation, how solving the problem can help in the particular area and how it can help to all people e.g. if the technology is advanced even more.
- If describing related work then only very high-level and mostly point out its limitations.
- Try to explain high-level principle of your method rather than going to details, try to explain the "magic trick" that allowed the method to work compared to the state-of-the-art.
-  Slides about results should focus on the most important results and those that show superiority compared to other methods. Of coarse cool videos are preferred and only graphs that are very clear should be showed.
- Have the last slide with either picture that overview your work or with video of your work. It is important to have it there during questions.
- During thesis defense presentation make sure to mention all work that you did to convince committee that you did a lot.
- For thesis defense prepare slides at the end with the questions from oponent and responses to them.

# Dissemination
**Without dissemination of your paper your work is for nothing**, because significantly fewer people will use it and cite it!!! Also the money spent on your work is not that effectively used unless you disseminate your work!!!
Most important aspects are:
- open-sourcing
- making video for your paper
- social media promotion of the paper
- arxiv version of the paper (if allowed by the journal)
- present your work at workshops (you present there existing works!!!)

Please follow [what to do after acceptance](https://docs.google.com/document/d/1yk85b1E0D7r40wmOvpb4QBNJNgV80EVDOSB7JID6mjA/edit)

# What is contribution

Many young PhD students look at contribution as: **"it is everything I did in the paper". That is wrong!** You should understand what is contribution as **"how does anything I show in the paper advance the respective field"**. That way you should never say that some existing method you implemented for your drone is a contribution, however, a contribution (although quite weak) could be that you compare it with other methods. A stronger contribution could be that you showed your algorithm workes better on some data than on other compared to baseline - and thus provide some insight into what to use on what data to the community. Contribution could be also using existing algorithm on new problems, or even proposing a new problem that has some real-world (ideally not minor) application. Contribtion is for sure solving some existing problem better than others or proposing some super new algorithm that performs at least on some data better. There are many many other examples, just think about contribution in its meaning: How does it really **"contribute"** to the knowledge in the field and to the humanity. 

BTW the paper should then focus on those parts that really contribute and do not spandspend unnecessary space (not beyond selfcontainment of the paper) on parts that are not the contributions. Also you should convince the readers that claimed contributions are really contributions!

# How to read papers

**Read only abstract, if good and relevant read the introduction. Based on those two you should be able to decide (or you should train your filter) if the work is a research noise or a signal.** There is nowadays so much research noise that it is necessary for you to only read what is really worth it! Ideal is to follow labs/professors that you know and are good in your topic. However, do also some exploration of not-known authors while keep in mind that if you start read it does not mean you should read it entirely, this will help you to procrastinate less and also avoid garbage papers.

# Where to publish and what to expect

- Review process in conferences vs. in journals **TODO**
- Where do we usually publish our conference articles (from best to worst):
  - Robotics: Science and Systems (RSS) - the highest quality conference in robotics, great quality papers comparable to journals, single-track conference
  - IEEE International Conference on Robotics and Automation (ICRA) - A-A* score conference
  - International Conference on Intelligent Robots and Systems (IROS) - A-A* score conference
  - IEEE International Conference on Automation Science and Engineering (CASE) - B score conference
  - International Conference on Unmanned Aircraft Systems (ICUAS) - not good conference, they take almost all papers
- Where do we usually publish our journal articles (from best to worst):
  - Science Robotics - top journal in robotics, ground-breaking research
  - The International Journal of Robotics Research (IJRR) - high-quality journal, large paper limit, more theoretical i.e. requires equations, proofs etc.
  - IEEE Robotics and Automation Letters (RA-L) - quick review process journal, short 8 pages, good quality articles
  - Autonomous Robots (AURO) - good quality journal, mostly about real deployment
  - Journal of Field Robotics (JFR) - good quality journal, mostly about real deployment
  - IEEE Robotics & Automation Magazine (RAM) - more general audience (magazine) journal
  - Journal of Intelligent & Robotic Systems (JINT) - not really good journal where you are able to push almost everything

# How research financing works
**TODO**

# Tips for future improvements

Please add Issues to this repo if you have some good tips on how to improve your writing or what to advice your colleagues. Also if you know some good program that helped you write/read/search.

