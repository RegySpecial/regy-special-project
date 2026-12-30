document.querySelector`#HTMLFilter`.addEventListener("input", function ()
{
  document.querySelectorAll`h1,p,pre`.forEach(element =>
  {
    element.style.display = new RegExp(`/${this.value}/`, 'g').test(element.textContent) || this.value == "" ? "" : "none"
  })
})