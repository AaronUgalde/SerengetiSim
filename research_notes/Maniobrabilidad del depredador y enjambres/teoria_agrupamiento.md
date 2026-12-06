# When grouping helps or hurts prey under predation: theory and verified references

How these notes were checked. I checked every reference's bibliographic data (authors, year, title, journal, volume, pages, DOI) against Crossref (api.crossref.org, Dec 2026). Each one is tagged with how much I read:
- **[ABS]**: I read the abstract (via OpenAlex, Semantic Scholar or the publisher).
- **[META]**: I verified only the metadata. The content description comes from my background knowledge of the paper and should be checked against the full text before it is cited for a specific claim.
- **[FT]**: I read the full text. No reference reached this level, because the full-text PDFs could not be parsed in this environment.

---

## 1. The main anti-predator benefits of grouping and the conditions they need

### Takeaway
Grouping protects prey through several separable mechanisms: dilution, reduced encounter (together called attack abatement), selfish-herd positioning, confusion, many-eyes vigilance, and collective escape waves (the Trafalgar effect). Each mechanism holds only under specific assumptions about the predator:
- **Dilution** needs a predator that takes about one prey per attack, so the kill does not scale with group size.
- **Encounter reduction** needs a searching predator whose detection does not grow in proportion to group size.
- **Selfish herd** needs attacks that come from outside the group, or a "domain of danger".
- **Confusion** needs a predator that must single out and track one target with a limited perceptual or neural system.
- **Vigilance** needs predators that can be detected in time.

### Cited findings

**Dilution and encounter-dilution (attack abatement)**
- **Foster & Treherne (1981).** Field evidence that individual risk falls with group size in the marine insect *Halobates robustus*, which is attacked by fish (*Sardinops sagax*). Attack rate on groups did not rise in proportion to group size, so per-capita risk fell roughly as 1/N. Foster, W.A. & Treherne, J.E. 1981. "Evidence for the dilution effect in the selfish herd from fish predation on a marine insect." *Nature* 293: 466–467. [META] — [doi:10.1038/293466a0](https://doi.org/10.1038/293466a0)
- **Turner & Pitcher (1986).** An ESS model, which they call "attack abatement". Neither avoidance (fewer encounters with the predator) nor dilution is advantageous on its own; only their combination reduces risk for grouped prey. This holds "even in the absence of predation at the margins" and without "the need for active group defense, evasion measures, or confusion of the predator". Turner, G.F. & Pitcher, T.J. 1986. "Attack abatement: a model for group protection by combined avoidance and dilution." *American Naturalist* 128: 228–240. [ABS] — [doi:10.1086/284556](https://doi.org/10.1086/284556)
- **Inman & Krebs (1987).** A short TREE commentary arguing that dilution and encounter effects must be assessed together. Inman, A.J. & Krebs, J. 1987. "Predation and group living." *Trends in Ecology & Evolution* 2: 31–32. [META] — [doi:10.1016/0169-5347(87)90093-0](https://doi.org/10.1016/0169-5347(87)90093-0)
- **Wrona & Dixon (1991).** A field test with caddisfly pupae (*Rhyacophila vao*) and a planarian predator (*Polycelis coronata*).
  - On its own, aggregation was costly through encounter: the chance of meeting a predator rose with pupal group size.
  - Dilution, arising from the predator's functional response, gave benefits.
  - The net (attack-abatement) effect was advantageous, because dilution was "not being entirely swamped" by the encounter cost.
  - The result depended on spatial scale.
  
  Wrona, F.J. & Dixon, R.W.J. 1991. "Group size and predation risk: a field analysis of encounter and dilution effects." *American Naturalist* 137: 186–201. [ABS] — [doi:10.1086/285153](https://doi.org/10.1086/285153)
- **Ioannou, Bartumeus, Krause & Ruxton (2011).** A 2D visual-angle model plus a stickleback experiment. Larger groups are more conspicuous, but in a finite population they are also fewer and farther apart, so "prey are found with more difficulty when they aggregate". This makes the encounter effect a benefit rather than a cost for visually searching predators. Ioannou, C.C., Bartumeus, F., Krause, J. & Ruxton, G.D. 2011. "Unified effects of aggregation reveal larger prey groups take longer to find." *Proc. R. Soc. B* 278: 2985–2990. [ABS; open access at PMC3151713] — [doi:10.1098/rspb.2011.0003](https://doi.org/10.1098/rspb.2011.0003)
- **Lehtonen & Jaatinen (2016), review.**
  - They argue that the dilution effect is central to "safety in numbers".
  - Dilution can shape life-history evolution, and can even favour gregariousness in sessile organisms that cannot respond to predators behaviourally.
  - They then review satiation, selfish herding, confusion and group vigilance.
  
  Lehtonen, J. & Jaatinen, K. 2016. "Safety in numbers: the dilution effect and other drivers of group life in the face of danger." *Behavioral Ecology and Sociobiology* 70(4): 449–458. [ABS, from a search summary of the abstract only; full text is paywalled] — [doi:10.1007/s00265-016-2075-5](https://doi.org/10.1007/s00265-016-2075-5)

**Selfish herd**
- **Hamilton (1971).** Each individual has a "domain of danger", the area closer to it than to any neighbour. A predator appearing at a random point takes the nearest prey. Individuals can shrink their domain by moving between or toward neighbours, so aggregation emerges from selfish behaviour with no group-level benefit. Hamilton, W.D. 1971. "Geometry for the selfish herd." *Journal of Theoretical Biology* 31: 295–311. [META; around 4,200 citations in OpenAlex] — [doi:10.1016/0022-5193(71)90189-5](https://doi.org/10.1016/0022-5193(71)90189-5)
- **Morton et al. (1994).** Simulations testing which simple movement rules, such as moving to the nearest neighbour or to the local centroid, actually reduce relative predation risk in a Hamiltonian setting. Morton, T.L., Haefner, J.W., Nugala, V., Decino, R.D. & Mendes, L. 1994. "The selfish herd revisited: do simple movement rules reduce relative predation risk?" *J. Theor. Biol.* 167: 73–79. [META] — [doi:10.1006/jtbi.1994.1051](https://doi.org/10.1006/jtbi.1994.1051)
- **Viscido, Miller & Wethey (2002).** The "dilemma of the selfish herd": the simple rules Hamilton proposed (for example, nearest-neighbour approach) do not reliably produce compact groups or lower risk, so more realistic movement rules are needed. Viscido, S.V., Miller, M. & Wethey, D.S. 2002. "The dilemma of the selfish herd: the search for a realistic movement rule." *J. Theor. Biol.* 217: 183–194. [META] — [doi:10.1006/jtbi.2002.3025](https://doi.org/10.1006/jtbi.2002.3025)
- **Reluga & Viscido (2005).** Simulated evolution of selfish-herd movement rules. Reluga, T.C. & Viscido, S. 2005. "Simulated evolution of selfish herd behavior." *J. Theor. Biol.* 234: 213–225. [META] — [doi:10.1016/j.jtbi.2004.11.035](https://doi.org/10.1016/j.jtbi.2004.11.035)
- **James, Bennett & Krause (2004).** If predators detect or attack only within a limited range (a "limited domain of danger"), the geometric conclusions change compared with Hamilton's unlimited domains. James, R., Bennett, P.G. & Krause, J. 2004. "Geometry for mutualistic and selfish herds: the limited domain of danger." *J. Theor. Biol.* 228: 107–113. [META] — [doi:10.1016/j.jtbi.2003.12.005](https://doi.org/10.1016/j.jtbi.2003.12.005)
- **Wood & Ackland (2007).** An individual-based model evolved with a genetic algorithm under predation and foraging.
  - Their work "suggests that flock or herd formation is likely to be driven by predator avoidance".
  - Fitness depends strongly on which other phenotypes are present.
  - Two distinct evolved group types, each stable against mutation, can arise under the same conditions (an analogy with multiple Nash equilibria).
  
  Wood, A.J. & Ackland, G.J. 2007. "Evolving the selfish herd: emergence of distinct aggregating strategies in an individual-based model." *Proc. R. Soc. B* 274: 1637–1642. [ABS; open access at PMC2169279] — [doi:10.1098/rspb.2007.0306](https://doi.org/10.1098/rspb.2007.0306)
- **King et al. (2012).** GPS tracking of a sheep flock approached by a herding dog. Sheep showed "a strong attraction towards the centre of the flock under threat", and a simple model reproduced the pattern. The abstract contrasts the many-eyes and selfish-herd ideas. King, A.J., Wilson, A.M., Wilshin, S.D., Lowe, J., Haddadi, H., Hailes, S. & Morton, A.J. 2012. "Selfish-herd behaviour of sheep under threat." *Current Biology* 22: R561–R562. [ABS; open access] — [doi:10.1016/j.cub.2012.05.008](https://doi.org/10.1016/j.cub.2012.05.008)
  - Crossref confirmed the first six authors (King, Wilson, Wilshin, Lowe, Haddadi, Hailes). "Morton, A.J." as the last author is from memory, so check it on the publisher page.
- **Olson, Knoester & Adami (2016).** In digital evolution, *how predators attack* decides whether the selfish herd evolves. Density-dependent predation, where the predator targets dense areas, generalises Hamilton's domain of danger and is a sufficient selective force for the selfish herd. They describe this as refining "the assumptions of the selfish herd hypothesis". Olson, R.S., Knoester, D.B. & Adami, C. 2016. "Evolution of swarming behavior is shaped by how predators attack." *Artificial Life* 22: 299–318. [ABS] — [doi:10.1162/artl_a_00206](https://doi.org/10.1162/artl_a_00206)

**Confusion effect**
- **Neill & Cullen (1974).** Laboratory experiments with squid, cuttlefish and pike (ambush predators) and perch (a chasing predator).
  - For all four, success per encounter fell as shoal size rose from 1 to 6 to 20 prey.
  - For ambush predators, shoals disrupted the "optimal" attack sequence.
  - For the chasing perch, shoals forced it "continually to switch targets during his pursuit".
  - The authors suggest predators in nature may focus on prey that are conspicuous or separated from the school.
  
  Neill, S.R.St.J. & Cullen, J.M. 1974. "Experiments on whether schooling by their prey affects the hunting behaviour of cephalopods and fish predators." *Journal of Zoology* 172: 549–569. [ABS] — [doi:10.1111/j.1469-7998.1974.tb04385.x](https://doi.org/10.1111/j.1469-7998.1974.tb04385.x)
- **Landeau & Terborgh (1986).** Largemouth bass attacking silverside shoals. Capture success fell steeply with shoal size, but this protection vanished when one or more "odd" (differently coloured) prey were present. Confusion and the oddity effect are therefore two sides of the same coin. Landeau, L. & Terborgh, J. 1986. "Oddity and the 'confusion effect' in predation." *Animal Behaviour* 34: 1372–1380. [META] — [doi:10.1016/s0003-3472(86)80208-1](https://doi.org/10.1016/s0003-3472(86)80208-1)
- **Krakauer (1995).** A connectionist (neural-network) model. Confusion arises because many prey overload a limited perceptual "bottleneck" in the predator's sensory map, which degrades its ability to localise a single target. Krakauer, D.C. 1995. "Groups confuse predators by exploiting perceptual bottlenecks: a connectionist model of the confusion effect." *Behavioral Ecology and Sociobiology* 36: 421–429. [META] — [doi:10.1007/bf00177338](https://doi.org/10.1007/bf00177338)
- **Tosh, Jackson & Ruxton (2006).** An artificial-neural-network model of how retinal images are reconstructed into an internal spatial map.
  - It predicts a U-shaped relationship between targeting accuracy and group size, which was confirmed with humans acting as "predators".
  - Confusion is reduced when the target is relatively more intense (brighter), when the group is heterogeneous, or when the target is isolated.
  - "Group compaction per se is not predicted to worsen predator confusion."
  
  Tosh, C.R., Jackson, A.L. & Ruxton, G.D. 2006. "The confusion effect in predatory neural networks." *American Naturalist* 167: E52–E65. [ABS] — [doi:10.1086/499413](https://doi.org/10.1086/499413)
- **Ruxton, Jackson & Tosh (2007).** Humans "capturing" moving on-screen targets with a mouse.
  - Confusion occurs even without coordinated prey behaviour.
  - A prey item only loosely associated with a group still benefits.
  - So confusion "can arise under less specialist circumstances than previously realized".
  
  Ruxton, G.D., Jackson, A.L. & Tosh, C.R. 2007. "Confusion of predators does not rely on specialist coordinated behavior." *Behavioral Ecology* 18: 590–596. [ABS] — [doi:10.1093/beheco/arm009](https://doi.org/10.1093/beheco/arm009)
- **Jeschke & Tollrian (2007).** The key paper for the predator-trait question.
  - Experiments: *Aeshna* (dragonfly) and *Chaoborus* (phantom midge) larvae became confused at high *Daphnia* densities; *Libellula* (dragonfly) and *Triturus* (newt) larvae did not.
  - A literature synthesis found confusion in 16 of 25 predator–prey systems studied to date.
  - Tactile predators appear generally susceptible. Visual predators are susceptible mainly when their prey is highly agile, which the authors attribute to the superiority of the visual system.
  
  Jeschke, J.M. & Tollrian, R. 2007. "Prey swarming: which predators become confused and why?" *Animal Behaviour* 74(3): 387–393. [ABS, paraphrased from the authors' institutional page; the PDF could not be parsed] — [doi:10.1016/j.anbehav.2006.08.020](https://doi.org/10.1016/j.anbehav.2006.08.020); [abstract page](http://www.bcp.fu-berlin.de/en/biologie/arbeitsgruppen/zoologie/ag_jeschke/publikationen/2007_jeschke_prey/index.html); [PDF at Ruhr-Uni Bochum](https://www.ruhr-uni-bochum.de/ecoevo/Bilder/pubs/tollrianpu/Jeschke%20&%20Tollrian%202007.pdf)
- **Ioannou, Tosh, Neville & Krause (2008).** Three-spined sticklebacks attacking *Daphnia magna*.
  - Attack success fell with group size.
  - The fall corresponded to more *spatial targeting error*, as the neural-network models predict.
  - *Number of targets*, rather than density or area, had the greatest effect on reducing attack rate.
  - The authors place the ultimate cause of confusion in "information processing constraints of predators".
  
  Ioannou, C.C., Tosh, C.R., Neville, L. & Krause, J. 2008. "The confusion effect—from neural networks to reduced predation risk." *Behavioral Ecology* 19: 126–130. Published online 2007; the print year is 2008. [ABS; green open access] — [doi:10.1093/beheco/arm109](https://doi.org/10.1093/beheco/arm109)
- **Tosh (2011).** A theoretical analysis of when confusion-based (negative density-dependent) selection on prey aggregations operates. Tosh, C.R. 2011. "Which conditions promote negative density dependent selection on prey aggregations?" *J. Theor. Biol.* 281: 24–30. [META; the HAL open-access copy (hal-00708525) was blocked to automated access, so I could not read its content] — [doi:10.1016/j.jtbi.2011.04.014](https://doi.org/10.1016/j.jtbi.2011.04.014)
- **Hogan, Hildenbrandt, Scott-Samuel, Cuthill & Hemelrijk (2017).** Human "predators" tracking a target in realistically simulated 3D starling flocks (StarDisplay). Starlings "appear to be safer from predation in larger and denser flocks", which suggests that actively increasing density under attack can strengthen confusion. Hogan, B.G. et al. 2017. "The confusion effect when attacking simulated three-dimensional starling flocks." *Royal Society Open Science* 4: 160564. [ABS; open access] — [doi:10.1098/rsos.160564](https://doi.org/10.1098/rsos.160564)
  - Note a tension with Tosh et al. (2006), which predicts that compaction alone does not increase confusion.
- **Olson, Hintze, Dyer, Knoester & Adami (2013).** In an evolutionary predator–prey model, predator confusion is a *sufficient* selection pressure for swarming to evolve.
  - The effect on prey in turn favours frontally oriented, high-resolution visual systems in predators.
  - Swarming changes the shape of the predator's functional response.
  
  Olson, R.S. et al. 2013. "Predator confusion is sufficient to evolve swarming behaviour." *J. R. Soc. Interface* 10: 20130305. [ABS; open access at PMC4043163, but the full text was blocked to automated fetch] — [doi:10.1098/rsif.2013.0305](https://doi.org/10.1098/rsif.2013.0305)
- **Ioannou, Guttal & Couzin (2012).** Real bluegill sunfish hunting mobile *virtual* prey. Prey with attraction and alignment tendencies formed coordinated groups and "were rarely attacked". Collective motion can therefore be selected by predation "without prey being able to detect and respond to predators". Ioannou, C.C., Guttal, V. & Couzin, I.D. 2012. "Predatory fish select for coordinated collective motion in virtual prey." *Science* 337: 1212–1215. [ABS] — [doi:10.1126/science.1218919](https://doi.org/10.1126/science.1218919)

**Many eyes, vigilance, Trafalgar effect, oddity**
- **Pulliam (1973).** A model in which the probability that at least one flock member detects an approaching predator rises with flock size. This allows each individual to reduce its own vigilance (the "many-eyes" or group-size effect). Pulliam, H.R. 1973. "On the advantages of flocking." *J. Theor. Biol.* 38: 419–422. [META] — [doi:10.1016/0022-5193(73)90184-7](https://doi.org/10.1016/0022-5193(73)90184-7)
- **Lima (1995).** A critical review of the group-size effect on vigilance. Lima questions the standard assumptions that detection spreads collectively and instantly to non-detectors and that vigilance is coordinated. He argues that many models overstate collective detection and that dilution may explain much of the group-size effect. Lima, S.L. 1995. "Back to the basics of anti-predatory vigilance: the group-size effect." *Animal Behaviour* 49: 11–20. [META] — [doi:10.1016/0003-3472(95)80149-9](https://doi.org/10.1016/0003-3472(95)80149-9)
- **Treherne & Foster (1981).** The "Trafalgar effect": in *Halobates* groups, avoidance reactions spread through the group faster than an approaching predator. Even individuals that have not detected the threat therefore get early warning. Treherne, J.E. & Foster, W.A. 1981. "Group transmission of predator avoidance behaviour in a marine insect: the Trafalgar effect." *Animal Behaviour* 29: 911–917. [META] — [doi:10.1016/s0003-3472(81)80028-0](https://doi.org/10.1016/s0003-3472(81)80028-0)
- **Oddity effect.** Predators preferentially attack phenotypically or spatially odd individuals, which cancels the confusion benefit for those individuals.
  - Landeau & Terborgh (1986), above.
  - Milinski, M. 1977. "Experiments on the selection by predators against spatial oddity of their prey." *Zeitschrift für Tierpsychologie* 43: 311–325. [META] — [doi:10.1111/j.1439-0310.1977.tb00078.x](https://doi.org/10.1111/j.1439-0310.1977.tb00078.x)

**Book overview**
- Krause, J. & Ruxton, G.D. 2002. *Living in Groups*. Oxford University Press (Oxford Series in Ecology and Evolution). ISBN 978-0-19-850818-2.
  - I did not verify this in Crossref, so confirm the ISBN.
  - It is the standard synthesis of the costs and benefits of grouping. Chapter 2 deals with predation: dilution, encounter, selfish herd, confusion, vigilance and group defence.

### Inferences
- The mechanisms differ in what they require of the predator. This is the natural way to frame "it depends on the predator":
  - Dilution requires only that each attack takes about one prey.
  - The selfish herd requires an attack geometry: attacks from outside, or targeting of the nearest prey.
  - Confusion requires a perceptual or attentional limit, together with the need to track and intercept a single target.
- The neural-network literature (Krakauer 1995; Tosh et al. 2006; Ioannou et al. 2008) treats confusion as *information degradation* in the predator's sensory map. That fits a framing where the predator's sensory information is a parameter.

### Gaps
- I could not read Hamilton 1971, Pulliam 1973, Lima 1995, Krakauer 1995, Landeau & Terborgh 1986, Foster & Treherne 1981 or Treherne & Foster 1981 in full or in abstract. Their descriptions above come from background knowledge and should be checked before quoting.
- I did not verify Krause & Ruxton (2002) in a database.

---

## 2. When grouping is costly or neutral

### Takeaway
Grouping becomes costly when:
- detection grows faster than linearly with group size, or encounters are not reduced (for example, when prey are not limited in number, or predators detect groups from far away);
- the predator can take several prey per attack (bulk or area feeders such as baleen whales, or engulfing predators);
- predators specialise on groups through herding, bait-balling, or coordinated or alternating group attacks;
- an individual is odd or peripheral.

Grouping is also neutral or reduced when predators preferentially target dense regions, unless prey evolve counter-strategies.

### Cited findings
- **Encounter costs.** Wrona & Dixon (1991) found that the encounter probability with a predator, and the local predator density, rose with prey group size, a cost that dilution only offset. This shows grouping can carry a real encounter cost in the field. [ABS] — [doi:10.1086/285153](https://doi.org/10.1086/285153)
- **Conspicuousness versus rarity.** Ioannou et al. (2011) point out that earlier work "suggested that larger groups of prey are more conspicuous to predators". Their finite-population analysis reverses this for visual search, but only because groups become fewer and farther apart. If the population is not finite or fixed, or detection is not visual-angle limited (for example, acoustic or olfactory cues that sum over individuals), the cost can reappear. The inference about non-visual detection is mine. [ABS] — [doi:10.1098/rspb.2011.0003](https://doi.org/10.1098/rspb.2011.0003)
- **Dilution needs dilution to be stronger than the encounter cost.** Turner & Pitcher (1986) show that neither avoidance nor dilution alone favours grouping. [ABS] — [doi:10.1086/284556](https://doi.org/10.1086/284556)
- **Group-hunting predators exploiting schools.** Herbert-Read et al. (2016) studied sailfish (*Istiophorus platypterus*) alternating attacks on sardine schools (*Sardinella aurita*).
  - Only 24% of attacks caught a prey, but multiple prey were injured in 95% of attacks.
  - Capture speed rose with the cumulative injury level of the school.
  - A model showed group hunting gives major efficiency gains for groups of up to 70 hunters, without spatial coordination ("proto-cooperation").
  
  Herbert-Read, J.E., Romanczuk, P., Krause, S., Strömbom, D., Couillaud, P., Domenici, P. et al. 2016. "Proto-cooperation: group hunting sailfish improve hunting success by alternating attacks on grouping prey." *Proc. R. Soc. B* 283: 20161671. [ABS; open access; a correction was published at doi:10.1098/rspb.2016.2586] — [doi:10.1098/rspb.2016.1671](https://doi.org/10.1098/rspb.2016.1671)
  - Bill-slashing through the school injures several prey per pass. This is an attack mode that turns grouping into a cost, or at least weakens dilution.
- **Coordinated group hunting.** Handegard et al. (2012) used high-resolution sonar on wild fish. Predators hunting in coordinated groups achieved higher success, and the work quantified collective information transfer (waves of evasion) within the prey school. The details are from background knowledge, since I did not get the abstract. Handegard, N.O., Boswell, K.M., Ioannou, C.C., Leblanc, S.P., Tjøstheim, D.B. & Couzin, I.D. 2012. "The dynamics of coordinated group hunting and collective information transfer among schooling prey." *Current Biology* 22: 1213–1217. [META; bronze open access] — [doi:10.1016/j.cub.2012.04.050](https://doi.org/10.1016/j.cub.2012.04.050)
- **Predators that disperse groups and pick off isolated prey.** Demšar et al. (2015) evolved predator agents that use "composite tactics" against polarized prey groups. When confusion operates, predators that first disperse the prey and then pick off isolated individuals are "much better hunter[s]". They also found that "predator confusion plays an important role in the evolution of composite tactics". Demšar, J., Hemelrijk, C.K., Hildenbrandt, H. & Lebar Bajec, I. 2015. "Simulating predator attacks on schools: evolving composite tactics." *Ecological Modelling* 304: 22–33. [ABS; open access] — [doi:10.1016/j.ecolmodel.2015.02.018](https://doi.org/10.1016/j.ecolmodel.2015.02.018)
- **Attack mode determines the outcome.** In Olson, Knoester & Adami (2016), the selfish herd evolved only under certain attack modes, specifically density-dependent predation. [ABS] — [doi:10.1162/artl_a_00206](https://doi.org/10.1162/artl_a_00206)
- **Oddity and isolation.**
  - Neill & Cullen (1974) note that predators may restrict attacks to individuals that are conspicuous or separated from the school. [ABS] — [doi:10.1111/j.1469-7998.1974.tb04385.x](https://doi.org/10.1111/j.1469-7998.1974.tb04385.x)
  - Tosh et al. (2006) predict that confusion is reduced by target isolation, heterogeneity and relative intensity. [ABS] — [doi:10.1086/499413](https://doi.org/10.1086/499413)
- **Non-monotonic effect of group size.** Tosh et al. (2006) predict, and confirm with humans, a U-shaped relationship between accuracy and group size. Very large groups may therefore not confuse more than intermediate ones. [ABS] — [doi:10.1086/499413](https://doi.org/10.1086/499413)

### Inferences
- **Bulk feeders.** For bulk or engulfment feeders such as lunge-feeding baleen whales, where intake per attack scales with local prey density, aggregation raises per-capita risk. Dilution assumes about one kill per attack. I found no verified primary source on this in this pass; see Gaps.
- **Countermeasures to confusion.** Predators can offset confusion through attack tactics: splitting the group, targeting odd or isolated prey, or attacking in groups and in sequence. Whether confusion "matters" therefore depends both on the predator's tactical flexibility, including its manoeuvrability needed to separate and chase single prey, and on its perceptual limits.

### Gaps
- I found no verified primary source in this pass for bait-ball or engulfment predators (humpback whales or dolphins herding prey) being favoured by prey aggregation. Candidates to verify include work on lunge-feeding rorquals and density-dependent intake (for example, Goldbogen et al.) and on dolphins herding bait balls. They are not cited here because I did not verify them.
- The "attack-abatement" literature contains no formal treatment of predators detecting by summed non-visual cues. That point is my inference.

---

## 3. What theory says about predator traits (attack mode, speed, manoeuvrability, sensory limits, target selection) that decide whether these benefits apply

### Takeaway
The clearest empirical statement comes from **Jeschke & Tollrian (2007)**: confusion is not universal. It was found in 16 of 25 predator–prey systems. Tactile predators are generally confusable, whereas *visual* predators become confused mainly when prey are *highly agile*. This implies that confusion depends on the balance between the predator's sensory and tracking capacity and the prey's escape agility, which in turn relates to the predator's ability to follow and correct course.

The neural-network work locates confusion in limited information processing (Krakauer 1995; Tosh et al. 2006; Ioannou et al. 2008). The evolutionary simulations show that both how predators attack (Olson et al. 2016) and predator vision (Olson et al. 2013) determine which grouping mechanisms evolve.

### Cited findings
- **Sensory mode.** Jeschke & Tollrian (2007) report that tactile predators appear generally susceptible to confusion. Visual predators are susceptible "mainly when their prey is highly agile", which the authors attribute to the superiority of the visual sensory system. [ABS] — [doi:10.1016/j.anbehav.2006.08.020](https://doi.org/10.1016/j.anbehav.2006.08.020); [abstract](http://www.bcp.fu-berlin.de/en/biologie/arbeitsgruppen/zoologie/ag_jeschke/publikationen/2007_jeschke_prey/index.html)
- **Confusion varies between predators of the same type.** Two odonate larvae differed: *Aeshna* was confused and *Libellula* was not. *Chaoborus* was confused and the newt *Triturus* was not. Even predators in the same group therefore differ. [ABS] — same source.
- **Attack mode: ambush versus chase.** Neill & Cullen (1974) found that shoals disrupted ambush predators (squid, cuttlefish, pike) by interfering with their attack sequence. In the chasing perch, shoals forced continual target switching during pursuit. This is the mechanism by which a pursuit predator's need to track a single target interacts with group size. [ABS] — [doi:10.1111/j.1469-7998.1974.tb04385.x](https://doi.org/10.1111/j.1469-7998.1974.tb04385.x)
- **Information-processing limit.** Ioannou et al. (2008) found that the fall in stickleback success matched greater spatial targeting error, and that the number of targets mattered most. The ultimate cause is the predator's "information processing constraints". [ABS] — [doi:10.1093/beheco/arm109](https://doi.org/10.1093/beheco/arm109)
- **Predator visual architecture.**
  - In Olson et al. (2013), confusion-driven prey swarming favoured "frontally oriented, high-resolution visual systems" in predators.
  - Predator sensory structure and prey grouping therefore coevolve.
  - Confusion alone was sufficient to evolve swarming in their model.
  
  [ABS] — [doi:10.1098/rsif.2013.0305](https://doi.org/10.1098/rsif.2013.0305)
- **Attack mode (target selection).** Olson, Knoester & Adami (2016) found that *how* predators attack (for example, attacking density hot-spots versus random individuals) is "critical to the evolution of the selfish herd". [ABS] — [doi:10.1162/artl_a_00206](https://doi.org/10.1162/artl_a_00206)
- **Predator tactics.** Demšar et al. (2015) found that when confusion is present, predators evolve composite tactics such as dispersing the group and targeting the most isolated prey. Prey "delayed response" is an effective defence. [ABS] — [doi:10.1016/j.ecolmodel.2015.02.018](https://doi.org/10.1016/j.ecolmodel.2015.02.018)
- **Prey motion and predator selectivity.** In Ioannou, Guttal & Couzin (2012), real bluegill predators attacked uncoordinated virtual prey more than coordinated groups. Predator target-selection biases alone can therefore select for collective motion. [ABS] — [doi:10.1126/science.1218919](https://doi.org/10.1126/science.1218919)
- **Strength of confusion versus group density and size.**
  - Hogan et al. (2017): larger and denser 3D flocks reduced capture by human predators. [ABS] — [doi:10.1098/rsos.160564](https://doi.org/10.1098/rsos.160564)
  - Tosh et al. (2006): compaction alone is not predicted to worsen confusion. [ABS] — [doi:10.1086/499413](https://doi.org/10.1086/499413)
  - Ioannou et al. (2008): the number of targets, not density, had the greatest effect. [ABS] — [doi:10.1093/beheco/arm109](https://doi.org/10.1093/beheco/arm109)
  - These sources partly conflict about the role of density.
- **Confusion does not require coordination.** Ruxton et al. (2007) found that confusion needs no coordinated prey behaviour and benefits loosely associated individuals. A predator facing any nearby multiple targets can be affected. [ABS] — [doi:10.1093/beheco/arm009](https://doi.org/10.1093/beheco/arm009)

### Inferences (relevant to the paper's argument)
- Jeschke & Tollrian's finding that visual predators are confused only when prey are highly agile is the most direct empirical support for the paper's thesis.
  - Prey agility relative to the predator matters because an agile prey forces the predator to re-acquire and re-track its target, which exposes the perceptual bottleneck.
  - A predator that is more manoeuvrable, or that has richer sensory information (better spatial resolution, a wider or frontal field), can keep a lock on one target. For such a predator confusion becomes weak, and swarming would need another driver: dilution, a selfish herd or vigilance.
  - Conversely, a poorly manoeuvrable predator, or one with poor sensory information, is easily confused, and confusion may then suffice for swarming to evolve (as in Olson et al. 2013).
  - This is a synthesis on my part. None of the verified sources states the manoeuvrability link explicitly. Jeschke & Tollrian frame it in terms of prey agility and the superiority of the visual system.
- Olson et al. (2013) found a coevolutionary push toward frontal, high-resolution predator vision under confusion. This suggests sensory information is an *evolvable* predator parameter that can erode the confusion benefit. That supports treating "need for confusion" as conditional on predator sensing.
- The partial conflict on density (Hogan 2017 versus Tosh 2006 and Ioannou 2008) means that how confusion is modelled matters: whether capture probability falls with the *number* of prey in view or with local *density*. A simulation paper should state its choice explicitly. Olson et al. 2013 used the number of nearby prey in the visual field, which I recall but did not verify in full text.

### Gaps
- I did not read the full text of Jeschke & Tollrian (2007), because the PDF could not be parsed. Their exact mechanistic discussion (for example, whether they mention predator speed or manoeuvrability, or attack-distance and escape-velocity ratios) is unverified.
- I could not read Tosh (2011), the J Theor Biol paper on conditions for negative density-dependent selection. Its specific conditions, which probably include attack mode and predator choice of group, remain unverified.
- I could not read Lehtonen & Jaatinen (2016) beyond a summary of the abstract. Whether it discusses predator traits explicitly is unknown.
- Not found in this pass: a formal theoretical model linking predator turning radius or manoeuvrability to the strength of confusion. The closest related literature is on predator–prey pursuit and escape manoeuvrability, for example Howland 1974 ("Optimal strategies for predator avoidance: the relative importance of speed and manoeuvrability", J Theor Biol 47: 333–350) and Domenici's work on escape responses. I did not verify these here, and they should be checked separately.
