## The places the explorer flies to.

type Spot* = object
  name*, x*, y*: string     ## its place, with all its digits
  width*: float
  same*: bool               ## whether the Julia set is shown at the same place, as large as the map
  julia*: bool              ## whether the Julia set is the big picture
  about*: string

const
  whole* = Spot(name: "Start", x: "-0.65", y: "0", width: 3.1)
  deepest* = 1e-32

let places*: seq[Spot] = @[
  Spot(name: "Rabbit", x: "-0.122561166876654", y: "0.744861766619744", width: 0.45, same: false, julia: true,
    about: "Douady's rabbit. Three rooms meet at every joint, because the path goes round a cycle of three."),
  Spot(name: "Seahorses", x: "-0.743643887037158704752191506114774", y: "0.131825904205311970493132056385139", width: 0.011, same: false, julia: false,
    about: "The seahorse valley, between the body and the head. The Julia set is made of the same tails."),
  Spot(name: "Twins", x: "-0.101096363845622161025785445738622565463805443", y: "0.956286510809141500771096057729977435809833337", width: 0.0004, same: true, julia: false,
    about: "Both pictures look at the same point, at the same scale. Deep enough, a Julia set and the map look alike, but for a turn and a stretch. The path of the exact point never leaves, and ours has 45 digits of it."),
  Spot(name: "Star", x: "-0.743643887037158704752191506114774", y: "0.131825904205311970493132056385139", width: 1.1e-12, same: false, julia: false,
    about: "Here float32 has long ended, and float64 is about to."),
  Spot(name: "The deepest", x: "-0.745118563479500062403910483077106616862226038", y: "0.131186402167944788925531457028670741781984002", width: 1.6e-26, same: false, julia: false,
    about: "A whole Mandelbrot set, a hundred million billion billion times smaller than the first. No float64 can tell its left from its right.")]
