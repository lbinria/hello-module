function init()
	hello_module.hello()
end

function draw_gui()

	imgui.Begin("Hello !")

	if imgui.Button("bump##btn_bump") then
		hello_module.bump()
	end

	imgui.End()

end


function update(dt)

end