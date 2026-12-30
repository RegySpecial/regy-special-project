document.querySelectorAll`#ID`.forEach(element =>
{
  element.addEventListener("mouseover", function (e)
  {
    document.querySelector("pre").style.display = "block"
    document.querySelector("pre").style.top = `${e.clientY}px`
    document.querySelector("pre").style.left = `${e.clientX}px`
    document.querySelector("pre").textContent = element.className
  }, 1)

  element.addEventListener("mousemove", function (e)
  {
    document.querySelector("pre").style.display = "block"
    document.querySelector("pre").style.top = `${e.clientY}px`
    document.querySelector("pre").style.left = `${e.clientX}px`
    document.querySelector("pre").textContent = element.className
  }, 1)

  element.addEventListener("mouseout", () =>
  {
    document.querySelector("pre").style.display = "none"
  }, 1)
})