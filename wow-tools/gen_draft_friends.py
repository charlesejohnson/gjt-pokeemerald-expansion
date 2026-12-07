#!/usr/bin/env python3
"""Write the ten draft-league friend trainers (Route 109 Seashore House, level 50)
into src/data/trainers.party. Idempotent: replaces blocks by id.
Teams come from 'Draft league sheet (in-depth)' > Draft Simulator.
Run from repo root: python3 wow-tools/gen_draft_friends.py"""
import re
F = {
 'SAM': ('Male','Cooltrainer M', [
  ('Garchomp','Life Orb','Jolly','Rough Skin',['Earthquake','Outrage','Swords Dance','Fire Fang']),
  ('Salamence','Choice Scarf','Naive','Intimidate',['Draco Meteor','Hydro Pump','Flamethrower','Hurricane']),
  ('Cloyster','Focus Sash','Jolly','Skill Link',['Icicle Spear','Rock Blast','Shell Smash','Ice Shard']),
  ('Dragalge','Black Sludge','Modest','Adaptability',['Draco Meteor','Sludge Bomb','Focus Blast','Toxic Spikes']),
  ('Miltank','Leftovers','Impish','Scrappy',['Body Slam','Milk Drink','Heal Bell','Earthquake']),
  ('Lanturn','Leftovers','Calm','Volt Absorb',['Scald','Volt Switch','Ice Beam','Heal Pulse'])]),
 'MEG': ('Female','Cooltrainer F', [
  ('Porygon-Z','Life Orb','Timid','Adaptability',['Tri Attack','Shadow Ball','Nasty Plot','Recover']),
  ('Typhlosion','Choice Specs','Timid','Blaze',['Eruption','Focus Blast','Fire Blast','Shadow Ball']),
  ('Scrafty','Leftovers','Careful','Intimidate',['Drain Punch','Knock Off','Bulk Up','Rest']),
  ('Volbeat','Leftovers','Bold','Prankster',['Roost','Baton Pass','Tail Glow','Thunder Wave']),
  ('Jynx','Focus Sash','Timid','Dry Skin',['Ice Beam','Psychic','Lovely Kiss','Nasty Plot']),
  ('Frosmoth','Leftovers','Timid','Ice Scales',['Quiver Dance','Ice Beam','Bug Buzz','Hurricane'])]),
 'AUSTIN': ('Male','Cooltrainer M', [
  ('Dusknoir','Leftovers','Impish','Frisk',['Shadow Sneak','Will-O-Wisp','Pain Split','Earthquake']),
  ('Weavile','Choice Band','Jolly','Pressure',['Knock Off','Icicle Crash','Ice Shard','Low Kick']),
  ('Chandelure','Choice Scarf','Timid','Flash Fire',['Shadow Ball','Fire Blast','Energy Ball','Trick']),
  ('Hatterene','Life Orb','Modest','Magic Bounce',['Psyshock','Dazzling Gleam','Mystical Fire','Trick Room']),
  ('Snorlax','Sitrus Berry','Adamant','Thick Fat',['Body Slam','Earthquake','Crunch','Rest']),
  ('Magnezone','Choice Specs','Modest','Magnet Pull',['Thunderbolt','Flash Cannon','Volt Switch','Tri Attack'])]),
 'TONY': ('Male','Cooltrainer M', [
  ('Indeedee','Psychic Seed','Calm','Psychic Surge',['Psychic','Follow Me','Helping Hand','Protect']),
  ('Primarina','Leftovers','Modest','Liquid Voice',['Hyper Voice','Moonblast','Sparkling Aria','Calm Mind']),
  ('Skeledirge','Leftovers','Bold','Unaware',['Torch Song','Shadow Ball','Slack Off','Will-O-Wisp']),
  ('Eevee','Eviolite','Bold','Adaptability',['Wish','Protect','Baby-Doll Eyes','Last Resort']),
  ('Ampharos','Sitrus Berry','Modest','Static',['Thunderbolt','Dragon Pulse','Focus Blast','Thunder Wave']),
  ('Parasect','Focus Sash','Adamant','Dry Skin',['Spore','Seed Bomb','X-Scissor','Leech Life'])]),
 'CHARLIE': ('Male','Cooltrainer M', [
  ('Gyarados','Leftovers','Jolly','Intimidate',['Waterfall','Dragon Dance','Earthquake','Ice Fang']),
  ('Honchkrow','Choice Band','Adamant','Moxie',['Brave Bird','Sucker Punch','Heat Wave','Superpower']),
  ('Slowbro','Leftovers','Bold','Regenerator',['Scald','Slack Off','Psychic','Thunder Wave']),
  ('Magmortar','Life Orb','Modest','Flame Body',['Flamethrower','Thunderbolt','Focus Blast','Earthquake']),
  ('Rhyperior','Weakness Policy','Adamant','Solid Rock',['Earthquake','Rock Blast','Megahorn','Stealth Rock']),
  ('Nidoqueen','Black Sludge','Bold','Poison Point',['Earth Power','Sludge Wave','Ice Beam','Toxic Spikes'])]),
 'TIM': ('Male','Cooltrainer M', [
  ('Tinkaton','Leftovers','Adamant','Mold Breaker',['Gigaton Hammer','Play Rough','Stealth Rock','Encore']),
  ('Slaking','Choice Band','Jolly','Truant',['Return','Earthquake','Fire Punch','Giga Impact']),
  ('Ludicolo','Life Orb','Modest','Swift Swim',['Hydro Pump','Giga Drain','Ice Beam','Rain Dance']),
  ('Marowak-Alola','Thick Club','Adamant','Lightning Rod',['Shadow Bone','Flare Blitz','Earthquake','Swords Dance']),
  ('Blissey','Leftovers','Bold','Natural Cure',['Soft-Boiled','Seismic Toss','Toxic','Heal Bell']),
  ('Mandibuzz','Leftovers','Impish','Overcoat',['Foul Play','Roost','Defog','Toxic'])]),
 'ZOEY': ('Female','Cooltrainer F', [
  ('Incineroar','Sitrus Berry','Adamant','Intimidate',['Flare Blitz','Knock Off','Fake Out','U-turn']),
  ('Azumarill','Sitrus Berry','Adamant','Huge Power',['Aqua Jet','Play Rough','Belly Drum','Superpower']),
  ('Salazzle','Life Orb','Timid','Corrosion',['Sludge Wave','Flamethrower','Nasty Plot','Protect']),
  ('Sandslash','Leftovers','Impish','Sand Rush',['Earthquake','Spikes','Rapid Spin','Knock Off']),
  ('Gardevoir','Choice Specs','Timid','Trace',['Moonblast','Psyshock','Shadow Ball','Focus Blast']),
  ('Klefki','Leftovers','Calm','Prankster',['Spikes','Thunder Wave','Foul Play','Play Rough'])]),
 'VEL': ('Male','Cooltrainer M', [
  ('Venusaur','Black Sludge','Bold','Chlorophyll',['Giga Drain','Sludge Bomb','Sleep Powder','Synthesis']),
  ('Weezing','Black Sludge','Bold','Levitate',['Sludge Bomb','Will-O-Wisp','Pain Split','Fire Blast']),
  ('Sinistcha','Leftovers','Calm','Hospitality',['Matcha Gotcha','Shadow Ball','Strength Sap','Rest']),
  ('Breloom','Life Orb','Adamant','Technician',['Mach Punch','Bullet Seed','Spore','Rock Tomb']),
  ('Swampert','Leftovers','Relaxed','Torrent',['Waterfall','Earthquake','Stealth Rock','Flip Turn']),
  ('Greninja','Life Orb','Timid','Protean',['Hydro Pump','Dark Pulse','Ice Beam','Gunk Shot'])]),
 'MALCOLM': ('Male','Cooltrainer M', [
  ('Dragonite','Lum Berry','Adamant','Multiscale',['Extreme Speed','Dragon Dance','Earthquake','Fire Punch']),
  ('Hitmontop','Leftovers','Impish','Intimidate',['Close Combat','Fake Out','Rapid Spin','Helping Hand']),
  ('Noivern','Choice Specs','Timid','Infiltrator',['Hurricane','Draco Meteor','Flamethrower','Boomburst']),
  ('Alakazam','Focus Sash','Timid','Magic Guard',['Psychic','Shadow Ball','Focus Blast','Energy Ball']),
  ('Clodsire','Leftovers','Careful','Unaware',['Earthquake','Recover','Toxic','Stealth Rock']),
  ('Avalugg','Leftovers','Impish','Sturdy',['Avalanche','Recover','Earthquake','Rapid Spin'])]),
 'ADAM': ('Male','Cooltrainer M', [
  ('Tyranitar','Choice Band','Adamant','Sand Stream',['Stone Edge','Crunch','Earthquake','Superpower']),
  ('Excadrill','Life Orb','Jolly','Sand Rush',['Earthquake','Iron Head','Rock Slide','Rapid Spin']),
  ('Corviknight','Leftovers','Impish','Pressure',['Brave Bird','Roost','Defog','U-turn']),
  ('Froslass','Focus Sash','Timid','Cursed Body',['Ice Beam','Shadow Ball','Spikes','Will-O-Wisp']),
  ('Togedemaru','Light Ball','Jolly','Lightning Rod',['Spiky Shield','Wild Charge','Zing Zap','Nuzzle']),
  ('Quagsire','Leftovers','Relaxed','Unaware',['Earthquake','Recover','Toxic','Spikes'])]),
}
ID = {'SAM':'TRAINER_DRAFT_SAM','MEG':'TRAINER_DRAFT_MEG','AUSTIN':'TRAINER_DRAFT_AUSTIN'}
def tid(k): return ID.get(k, 'TRAINER_DRAFT_'+k)
def block(k):
    g, pic, team = F[k]
    o = [f'=== {tid(k)} ===', f'Name: {k}', 'Class: Cooltrainer', f'Pic: {pic}', f'Gender: {g}',
         'Music: Male' if g=='Male' else 'Music: Female', 'Double Battle: Yes',
         'AI: Basic Trainer / Smart Mon Choices', '']
    for sp, it, nat, ab, mv in team:
        o += [f'{sp} @ {it}', 'Level: 50', f'Ability: {ab}', f'Nature: {nat}',
              'IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe'] + [f'- {m}' for m in mv] + ['']
    return '\n'.join(o) + '\n'
p = 'src/data/trainers.party'
s = open(p).read()
for k in F:
    t = tid(k)
    b = block(k)
    m = re.search(r'=== ' + t + r' ===\n.*?(?=\n=== TRAINER_|\Z)', s, re.S)
    if m: s = s[:m.start()] + b.rstrip('\n') + '\n' + s[m.end():]
    else: s = s.rstrip('\n') + '\n\n' + b
open(p, 'w').write(s)
print(len(F), 'trainers')
