package codegen

// easy_script knobs, previously hand-written dx::Toggle/Slider members.
// Edit here, run `just gen-config easy`, include the generated header.
manifests: {
	easy: {
		name: "easy"
		page: "easy"
		vars: {
			enabled: {kind: "toggle", default: true, path: "easy/enabled"}
			radius: {kind: "slider", default: 900.0, min: 100.0, max: 1500.0, path: "easy/radius"}
			harass_hp_pct: {kind: "slider", default: 0.6, min: 0.1, max: 1.0, path: "easy/harass_hp_pct"}
		}
	}
}
